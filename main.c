#include <sys/stat.h> // FIXME README
#include <fcntl.h>
#include <ctype.h>
#include <math.h>
#include <stdarg.h>
#include "Tree.c"

static FILE* Latex_log_file = NULL;
#define LATEX_LOG_FILE_NAME "latex_log.tex"

enum {MAIN_NORMAL = 0, MAIN_READ_ERROR = 1, MAIN_TREE_INIT_ERROR = 2};
typedef enum {CORRECT = 0, INCORRECT = 1}                                      Data_correctness_t;
typedef enum {W_TREE_NORMAL = 0, W_TREE_OPEN_ERROR = 1, W_TREE_TREE_ERROR = 2} W_tree_err_t;
typedef enum {OPTIMIZE_SUCCESS = 0, OPTIMIZE_INCORRECT_INPUT = 1,
              OPTIMIZE_INCORRECT_INFO = 2}                                     Optimize_report_t;
typedef enum {NEUT_ELEM_SUCCESS = 0, NEUT_ELEM_INCORRECT_INPUT = -1}           Neut_elem_report_t;
typedef enum {CONSTANT = 0, VARIABLE = 1, CALC_CONST_INCORRECT_INPUT = -1}     Calc_const_report_t;

#define INPUT_FILE_NAME "differentiator_input.txt"
#define OUTPUT_FILE_NAME "differentiator_output.txt"
#define MAX_VALUE_SIZE 200
#define MAX_MESSAGE_SIZE 200
#define MAX_FORMULA_SIZE 1000
#define MAX_NUMBER_SIZE 50

struct Operation_t {
    Operation_number_t operation_number;
    const char* operation_designation;
    const char diff_rule[MAX_MESSAGE_SIZE];
    Tree_node_t* (*OperationDiff)(Tree_t*, Tree_node_t*);
    Neut_elem_report_t (*OperationNeutElemOptimize)(Tree_t*, Tree_node_t**);
    Calc_const_report_t (*OperationCalcConstOptimize)(Tree_t*, Tree_node_t**);
    void (*OperationGetTexFormula)(Tree_node_t*, char**);
};

int GetOperationIndex(Operation_number_t operation_number); // REVIEW get op index

char* GetTextFileContent(const char* filename);

Tree_t* ReadTree(const char* filename);
Data_correctness_t RecursiveReadTree(Tree_t* tree, Tree_node_t* parent_node, Tree_node_t** branch,
                                     char* buffer, char** p_i_ptr);

W_tree_err_t WriteTree(Tree_t* tree, const char* filename);
void RecursiveWriteTree(FILE* output_file, Tree_node_t* current_node);

Data_correctness_t SetNodeValueAssignment(Tree_node_t* node, char* buffer);

bool CheckNil(char* i_ptr, char* buffer, ssize_t* p_offset);

char* GetValue(char** p_i_ptr, char* buffer);

void SkipSpaces(char** p_i_ptr);

Tree_node_t* Diff(Tree_t* new_tree, Tree_node_t* node);

Tree_node_t* Copy(Tree_t* new_tree, Tree_node_t* node);

Tree_node_t* DCLNode(Tree_t* new_tree, Node_kind_t node_kind, Tree_type_t value,
                     Tree_node_t* left_branch, Tree_node_t* right_branch);

Optimize_report_t Optimize(Tree_t* tree);

Neut_elem_report_t OptimizeNeutralElements(Tree_t* tree, Tree_node_t** branch);

Calc_const_report_t OptimizeCalculateConstant(Tree_t* tree, Tree_node_t** branch);

void KeepLeftBranch(Tree_t* tree, Tree_node_t** branch);

void KeepRightBranch(Tree_t* tree, Tree_node_t** branch);

void ReplaceNodeByNum(Tree_t* tree, Tree_node_t** branch, double number);

void StartTexLogging(void);

void EndTexLogging(void);

void TexDump(const char* message, int transformations_count, const char* formula, ...);

void GetTexFormula(Tree_node_t* node, char** p_in_buffer_prt);

void ToStrDouble(double number, char* str_number);

#include "Operations/operationsDCL.c"
#include "Operations/operationsDiff.c"
#include "Operations/operationsNeutElemOptimize.c"
#include "Operations/operationsCalcConstOptimize.c"
#include "Operations/operationsGetTexFormula.c"
#include "Operations/operations.c" // REVIEW file for each operation functions kind


int main() {
    StartTexLogging();

    Tree_t* input_tree = ReadTree(INPUT_FILE_NAME);
    if (input_tree == NULL)
        return MAIN_READ_ERROR;

    Tree_t* output_tree = TreeInit();
    if (input_tree == NULL)
        return MAIN_TREE_INIT_ERROR;

    char input_formula[MAX_FORMULA_SIZE] = {}; char* input_formula_ptr = input_formula;
    char output_formula[MAX_FORMULA_SIZE] = {}; char* output_formula_ptr = output_formula;

    GetTexFormula(input_tree->root, &input_formula_ptr);

    TreeGraphicDump(input_tree, "input tree");
    TexDump("input expression", 0, input_formula);

    Diff(output_tree, input_tree->root);

    Optimize(output_tree);

    GetTexFormula(output_tree->root, &output_formula_ptr);

    TreeGraphicDump(output_tree, "output tree");
    TexDump("output expression", 0, output_formula);

    WriteTree(output_tree, OUTPUT_FILE_NAME);

    TreeDestroy(input_tree);
    TreeDestroy(output_tree);

    EndTexLogging();

    return MAIN_NORMAL;
}


int GetOperationIndex(Operation_number_t operation_number) {
    for (short int op_index = 0; op_index < (sizeof(Operations) / sizeof(Operation_t)); op_index++) {
        if (Operations[op_index].operation_number == operation_number)
            return op_index;
    }

    return -1;
}


char* GetTextFileContent(const char* filename) { // REVIEW binary
    assert(filename != NULL);

    struct stat file_stat = {};
    stat(filename, &file_stat);

    char* content = (char*)calloc(file_stat.st_size, sizeof(char));
    if (content == NULL) {
        PrintErrorMessage("Failed to allocate memory", content);
        return NULL;
    }

    int file_descriptor = open(filename, O_RDONLY | O_BINARY);
    if (file_descriptor < 0) {
        PrintErrorMessage("Failed to open with mode O_RDONLY", filename);
        free(content);
        return NULL;
    }

    ssize_t code_size = read(file_descriptor, content, file_stat.st_size);
    if (code_size < 0) {
        PrintErrorMessage("Failed to read", filename);
        free(content);
        close(file_descriptor);
        return NULL;
    }

    close(file_descriptor);
    return content;
}


Tree_t* ReadTree(const char* filename) {
    assert(filename != NULL);

    Tree_t* tree = TreeInit();
    if (tree == NULL)
        return NULL;

    char* text_file_content = GetTextFileContent(filename);
    if (text_file_content == NULL) {
        TreeDestroy(tree);
        return NULL;
    }

    char* i_ptr = text_file_content;
    char buffer[MAX_VALUE_SIZE] = {};

    if (RecursiveReadTree(tree, NULL, &tree->root, buffer, &i_ptr) != CORRECT) {
        printf("Incorrect data:\n%s", text_file_content);
        TreeDestroy(tree);
        free(text_file_content);
        return NULL;
    }

    if (TREE_VERIFY(tree, LOUD) != TREE_NORMAL) {
        printf("Tree error\n");
        TreeDestroy(tree);
        free(text_file_content);
        return NULL;
    }

    free(text_file_content);
    return tree;
}

Data_correctness_t RecursiveReadTree(Tree_t* tree, Tree_node_t* parent_node, Tree_node_t** branch,
                                     char* buffer, char** p_i_ptr) { // REVIEW one argument functions reading
    assert(tree != NULL); assert(branch != NULL);

    SkipSpaces(p_i_ptr);
    if (*(*p_i_ptr)++ != '(') {
        printf("incorrect open notation '%c'\n", *(*p_i_ptr - 1));
        return INCORRECT;
    }

    ssize_t offset = 0;
    if (CheckNil(*p_i_ptr, buffer, &offset) == true) {
        *p_i_ptr += offset;
        *branch = NULL;
    }
    else {
        *branch = TreeAllocNode(tree, NONE, {}, parent_node, NULL, NULL);
        if (*branch == NULL) {
            PrintErrorMessage("Failed to allocate memory", *branch);
            return INCORRECT;
        }

        if (buffer[0] != '\0') {
            SetNodeValueAssignment(*branch, buffer);
            *p_i_ptr += offset;

            SkipSpaces(p_i_ptr);
            if (*(*p_i_ptr) != ')') {
                if (RecursiveReadTree(tree, *branch, &(*branch)->right_branch, buffer, p_i_ptr) != CORRECT)
                    return INCORRECT;
            }
        }
        else{
            if (RecursiveReadTree(tree, *branch, &(*branch)->left_branch, buffer, p_i_ptr) != CORRECT)
                return INCORRECT;

            if (GetValue(p_i_ptr, buffer)[0] == '\0') {
                printf("there isn't node name\n");
                return INCORRECT;
            }

            SetNodeValueAssignment(*branch, buffer);

            if (RecursiveReadTree(tree, *branch, &(*branch)->right_branch, buffer, p_i_ptr) != CORRECT)
                return INCORRECT;
        }
    }

    SkipSpaces(p_i_ptr);
    if (*(*p_i_ptr)++ != ')') {
        printf("incorrect close bracket notation '%c'\n", *(*p_i_ptr - 1));
        return INCORRECT;
    }

    return CORRECT;
}


W_tree_err_t WriteTree(Tree_t* tree, const char* filename) { // REVIEW nil
    assert(tree != NULL); assert(filename != NULL);

    FILE* output_file = fopen(filename, "w");
    if (output_file == NULL) {
        PrintErrorMessage("Failed to open with \"w\" permission", output_file);
        return W_TREE_OPEN_ERROR;
    }

    if (TREE_VERIFY(tree, LOUD) != TREE_NORMAL)
        return W_TREE_TREE_ERROR;

    RecursiveWriteTree(output_file, tree->root);

    fclose(output_file);
    return W_TREE_NORMAL;
}

void RecursiveWriteTree(FILE* output_file, Tree_node_t* current_node) {
    assert(output_file != NULL);

    if (current_node != NULL) {
        fputc('(', output_file);
        RecursiveWriteTree(output_file, current_node->left_branch);

        if (current_node->kind == NUM)
            fprintf(output_file, "%lf", current_node->value.number);
        else if (current_node->kind == OP)
            fprintf(output_file, "%s", GetDesignation(current_node->value.operation));
        else if (current_node->kind == VAR)
            fprintf(output_file, "%c", current_node->value.variable);
        else {
            printf("unknown node kind %d, it will be written as %s\n", current_node->kind, NIL);
            fprintf(output_file, "%s", NIL);
        }

        RecursiveWriteTree(output_file, current_node->right_branch);
        fputc(')', output_file);
    }
    else
        fprintf(output_file, ""); //fprintf(output_file, "%s", NIL);
}


Data_correctness_t SetNodeValueAssignment(Tree_node_t* node, char* buffer) {
    assert(node != NULL);

    double number;
    char dummy_buffer[MAX_VALUE_SIZE] = {};

    if (sscanf(buffer, "%lf %s", &number, dummy_buffer) == 1) {
        node->kind = NUM;
        node->value.number = number;
        return CORRECT;
    }
    else if ((buffer[1] == '\0') &&
             (((buffer[0] >= 'a') && (buffer[0] <= 'z')) ||
              ((buffer[0] >= 'A') && (buffer[0] <= 'Z')))) {
        node->kind = VAR;
        node->value.variable = buffer[0];
        return CORRECT;
    }

    for (short int op_index = 0; op_index < (sizeof(Op_designation) / sizeof(Op_designation_t));
         op_index++) {
        if (strcmp(buffer, Operations[op_index].operation_designation) == 0) {
            node->kind = OP;
            node->value.operation = Operations[op_index].operation_number;
            return CORRECT;
        }
    }

    return INCORRECT;
}


bool CheckNil(char* i_ptr, char* buffer, ssize_t* p_offset) { // REVIEW replace extra nil
    assert(i_ptr != NULL);

    char* i_ptr_fetch = i_ptr;

    if (strcmp(GetValue(&i_ptr_fetch, buffer), NIL) == 0) {
        *p_offset = i_ptr_fetch - i_ptr;
        return true;
    }

    *p_offset = i_ptr_fetch - i_ptr;
    return false;
}


char* GetValue(char** p_i_ptr, char* buffer) {
    assert(p_i_ptr != NULL); assert(buffer != NULL);

    SkipSpaces(p_i_ptr);

    char* last_not_space = NULL;

    char* in_buffer_ptr = buffer;
    for(; (**p_i_ptr != '(') && (**p_i_ptr != ')'); (*p_i_ptr)++) {
        if (!(isspace(**p_i_ptr) || (**p_i_ptr == '_')))
            last_not_space = in_buffer_ptr;

        if (**p_i_ptr == '_')
            *in_buffer_ptr++ = ' ';
        else
            *in_buffer_ptr++ = **p_i_ptr;
    }

    if (last_not_space == NULL)
        *buffer = '\0';
    else
        *(++last_not_space) = '\0';

    return buffer;
}


void SkipSpaces(char** p_i_ptr) {
    assert(p_i_ptr != NULL);

    for(; isspace(**p_i_ptr); (*p_i_ptr)++);
}


Tree_node_t* Diff(Tree_t* new_tree, Tree_node_t* node) { // REVIEW diff
    assert(new_tree != NULL); assert(node != NULL);

    Tree_node_t* result = NULL;

    char formula[MAX_FORMULA_SIZE] = {}; char* formula_ptr = formula;
    char differential[MAX_FORMULA_SIZE] = {}; char* differential_ptr = differential;

    GetTexFormula(node, &formula_ptr);

    switch (node->kind) {
        case NUM:
            GetTexFormula(result = _NUM(0), &differential_ptr);
            TexDump("derivative of constant is 0. derivative of:", 1, formula, differential);
            return result;
            break;
        case VAR:
            if (node->value.variable == 'x') {
                GetTexFormula(result = _NUM(1), &differential_ptr);
                TexDump("derivative of differentiation variable is 1. derivative of:", 1, formula, differential);
            }
            else {
                GetTexFormula(result = _NUM(0), &differential_ptr);
                TexDump("derivative of non-differentiation variable is 1. derivative of:", 1, formula, differential);
            }
            return result;
            break;

        case OP: {
            short int op_index = GetOperationIndex(node->value.operation);
            if (op_index >= 0) {
                char message[MAX_MESSAGE_SIZE] = {};
                snprintf(message, MAX_MESSAGE_SIZE, "according to rule $%s$. derivative of:", Operations[op_index].diff_rule);

                GetTexFormula(result = Operations[op_index].OperationDiff(new_tree, node), &differential_ptr);
                TexDump(message, 1, formula, differential);
                return result;
            }
            else {
                printf("unknown operation %d\n", node->value.operation);
                return NULL;
            }
            break;
        }

        default:
            return NULL;
            break;
    }
}


Tree_node_t* Copy(Tree_t* new_tree, Tree_node_t* node) {
    assert(new_tree != NULL);

    if (node != NULL)
        return DCLNode(new_tree, node->kind, node->value,
                       Copy(new_tree, node->left_branch), Copy(new_tree, node->right_branch));
    else
        return NULL;
}


Tree_node_t* DCLNode(Tree_t* new_tree, Node_kind_t node_kind, Tree_type_t value,
                     Tree_node_t* left_branch, Tree_node_t* right_branch) {
    assert (new_tree != NULL);

    Tree_node_t* new_node = TreeAllocNode(new_tree, node_kind, value, NULL, left_branch, right_branch);
    if (new_node == NULL)
        return NULL;

    if (new_node->left_branch != NULL)
        new_node->left_branch->parent = new_node;

    if (new_node->right_branch != NULL)
        new_node->right_branch->parent = new_node;

    new_tree->root = new_node;

    return new_node;
}


Optimize_report_t Optimize(Tree_t* tree) {
    assert(tree != NULL);

    int optimize_functions_count = 2;
    int optimize_function_number = 0;
    int unchanging_count = 0;
    int mem_size = 0;

    while (unchanging_count < optimize_functions_count) {
        mem_size = tree->size;

        switch (optimize_function_number) {
            case 0:
                if (OptimizeNeutralElements(tree, &tree->root) == NEUT_ELEM_INCORRECT_INPUT)
                    return OPTIMIZE_INCORRECT_INPUT;
                break;
            case 1:
                if (OptimizeCalculateConstant(tree, &tree->root) == CALC_CONST_INCORRECT_INPUT)
                    return OPTIMIZE_INCORRECT_INPUT;
                break;
            default:
                printf("incorrect optimize function number %d\n", optimize_function_number);
                return OPTIMIZE_INCORRECT_INFO;
                break;
        }

        optimize_function_number = (optimize_function_number + 1) % optimize_functions_count;

        if (tree->size == mem_size)
            unchanging_count++;
        else
            unchanging_count = 0;
    }

    return OPTIMIZE_SUCCESS;
}


Neut_elem_report_t OptimizeNeutralElements(Tree_t* tree, Tree_node_t** branch) {
    assert(tree != NULL); assert(branch != NULL);

    if (*branch != NULL) {
        char formula_1[MAX_FORMULA_SIZE] = {}; char* formula_1_ptr = formula_1;
        char formula_2[MAX_FORMULA_SIZE] = {}; char* formula_2_ptr = formula_2;
        char formula_3[MAX_FORMULA_SIZE] = {}; char* formula_3_ptr = formula_3;

        ssize_t mem_1_size = tree->size;
        GetTexFormula((*branch), &formula_1_ptr);

        if((OptimizeNeutralElements(tree, &(*branch)->left_branch) != NEUT_ELEM_SUCCESS) ||
           (OptimizeNeutralElements(tree, &(*branch)->right_branch) != NEUT_ELEM_SUCCESS))
            return NEUT_ELEM_INCORRECT_INPUT;

        ssize_t mem_2_size = tree->size;
        GetTexFormula((*branch), &formula_2_ptr);

        if ((*branch)->kind == OP) {
            short int op_index = GetOperationIndex((*branch)->value.operation);
            if (op_index >= 0) {
                Neut_elem_report_t result = Operations[op_index].OperationNeutElemOptimize(tree, branch);

                GetTexFormula((*branch), &formula_3_ptr);

                if ((mem_2_size != mem_1_size) &&
                    (tree->size != mem_2_size) && (result == NEUT_ELEM_SUCCESS))
                    TexDump("replacing neutral elements", 2, formula_1, formula_2, formula_3);
                else if ((mem_2_size != mem_1_size))
                    TexDump("replacing neutral elements", 1, formula_1, formula_2);
                else if ((tree->size != mem_2_size) && (result == NEUT_ELEM_SUCCESS))
                    TexDump("replacing neutral elements", 1, formula_2, formula_3);

                return result;
            }
            else {
                printf("unknown operation %d\n", (*branch)->value.operation);
                return NEUT_ELEM_INCORRECT_INPUT;
            }
        }
    }

    return NEUT_ELEM_SUCCESS;
}


Calc_const_report_t OptimizeCalculateConstant(Tree_t* tree, Tree_node_t** branch) {
    assert(tree != NULL); assert(branch != NULL);

    if (*branch != NULL) {
        char formula_1[MAX_FORMULA_SIZE] = {}; char* formula_1_ptr = formula_1;
        char formula_2[MAX_FORMULA_SIZE] = {}; char* formula_2_ptr = formula_2;
        char formula_3[MAX_FORMULA_SIZE] = {}; char* formula_3_ptr = formula_3;

        ssize_t mem_1_size = tree->size;
        GetTexFormula((*branch), &formula_1_ptr);

        Calc_const_report_t left_result = CALC_CONST_INCORRECT_INPUT;
        Calc_const_report_t right_result = CALC_CONST_INCORRECT_INPUT;

        if(((left_result = OptimizeCalculateConstant(tree, &(*branch)->left_branch)) == CALC_CONST_INCORRECT_INPUT) ||
           ((right_result = OptimizeCalculateConstant(tree, &(*branch)->right_branch)) == CALC_CONST_INCORRECT_INPUT))
            return CALC_CONST_INCORRECT_INPUT;

        ssize_t mem_2_size = tree->size;
        GetTexFormula((*branch), &formula_2_ptr);

        if ((left_result != CONSTANT) || (right_result != CONSTANT)) {
            if ((mem_2_size != mem_1_size))
                TexDump("calculating constants", 1, formula_1, formula_2);
            return VARIABLE;
        }

        if ((*branch)->kind == OP) {
            short int op_index = GetOperationIndex((*branch)->value.operation);
            if (op_index >= 0) {
                Calc_const_report_t result = Operations[op_index].OperationCalcConstOptimize(tree, branch);

                GetTexFormula((*branch), &formula_3_ptr);

                if ((mem_2_size != mem_1_size) &&
                    (tree->size != mem_2_size) && (result == CONSTANT))
                    TexDump("calculating constants", 2, formula_1, formula_2, formula_3);
                else if ((mem_2_size != mem_1_size))
                    TexDump("calculating constants", 1, formula_1, formula_2);
                else if ((tree->size != mem_2_size) && (result == CONSTANT))
                    TexDump("calculating constants", 1, formula_2, formula_3);

                return result;
            }
            else {
                printf("unknown operation %d\n", (*branch)->value.operation);
                return CALC_CONST_INCORRECT_INPUT;
            }
        }
        else if ((*branch)->kind == NUM)
            return CONSTANT;
        else if ((*branch)->kind == VAR)
            return VARIABLE;
        else {
            printf("unknown node kind %d\n", (*branch)->kind);
            return CALC_CONST_INCORRECT_INPUT;
        }
    }

    return CONSTANT;
}


void KeepLeftBranch(Tree_t* tree, Tree_node_t** branch) {
    assert(tree != NULL); assert(branch != NULL);
    assert(*branch != NULL); // important

    TreeDelBranch(tree, (*branch)->right_branch);

    Tree_node_t* mem_node = *branch;

    (*branch)->left_branch->parent = (*branch)->parent;
    *branch = (*branch)->left_branch;

    TreeFreeNode(tree, mem_node);
}

void KeepRightBranch(Tree_t* tree, Tree_node_t** branch) {
    assert(tree != NULL); assert(branch != NULL);
    assert(*branch != NULL); // important

    TreeDelBranch(tree, (*branch)->left_branch);

    Tree_node_t* mem_node = *branch;

    (*branch)->right_branch->parent = (*branch)->parent;
    *branch = (*branch)->right_branch;

    TreeFreeNode(tree, mem_node);
}

void ReplaceNodeByNum(Tree_t* tree, Tree_node_t** branch, double number) {
    assert(tree != NULL); assert(branch != NULL);
    assert(*branch != NULL); // important

    Tree_node_t* mem_node = (*branch)->parent;
    TreeDelBranch(tree, *branch);
    *branch = TreeAllocNode(tree, NUM, {.number = number}, mem_node, NULL, NULL);
}


void StartTexLogging(void) {
    Latex_log_file = fopen(LATEX_LOG_FILE_NAME, "w"); // REVIEW start tex logging end tex logging
    if (Latex_log_file == NULL)
        printf("Cant open %s with \"w\" permission, it wasn't open\n", LATEX_LOG_FILE_NAME);
    else {
        fprintf(Latex_log_file, "\\documentclass[a4paper,12pt]{article}\n");
        fprintf(Latex_log_file, "\\usepackage[a4paper,top=2cm,bottom=2cm,left=1.5cm,right=1.5cm,marginparwidth=0.75cm]{geometry}\n");
        fprintf(Latex_log_file, "\\usepackage{amsmath}\n");
        fprintf(Latex_log_file, "\\pagestyle{empty}\n");
        fprintf(Latex_log_file, "\\begin{document}\n\n");
    }
}


void EndTexLogging(void) {
    if (Latex_log_file != NULL) {
        fprintf(Latex_log_file, "\\end{document}\n");
        fclose(Latex_log_file);
    }
}


void TexDump(const char* message, int transformations_count, const char* formula, ...) {
    assert(message != NULL); assert(formula != NULL); // REVIEW dump double transformation

    if (Latex_log_file == NULL) {
        printf("note from %s(), line %d: %s isn't open, %s was cancelled\n",
               __func__, __LINE__, LATEX_LOG_FILE_NAME, __func__);
        return;
    }

    fprintf(Latex_log_file, "\\begin{center}\n");
    fprintf(Latex_log_file, "%s\\\\[1ex]\n", message);
    fprintf(Latex_log_file, "\\[%s", formula);

    va_list formula_ap;
    va_start(formula_ap, formula);

    for (int i = 0; i < transformations_count; i++) {
        char* i_formula = va_arg(formula_ap, char*);
        assert(i_formula != NULL);

        fprintf(Latex_log_file, " = %s", i_formula);
    }


    fprintf(Latex_log_file, "\\]\n");
    fprintf(Latex_log_file, "\\end{center}\n");
    fprintf(Latex_log_file, "\\vspace{0.5cm}\n\n");
}


void GetTexFormula(Tree_node_t* node, char** p_in_buffer_prt) { // TODO peredat ukazatel na nachalo ctobi sledit za raznicey
    assert(node != NULL); assert(p_in_buffer_prt != NULL); assert(*p_in_buffer_prt != NULL);

    switch (node->kind) {
        case NUM: {
            char str_number[MAX_NUMBER_SIZE] = {};
            ToStrDouble(node->value.number, str_number);

            *p_in_buffer_prt += sprintf(*p_in_buffer_prt, "%s", str_number);
            break;
        }
        case VAR:
            *p_in_buffer_prt += sprintf(*p_in_buffer_prt, "%c", node->value.variable);
            break;

        case OP: {
            short int op_index = GetOperationIndex(node->value.operation);
            if (op_index >= 0)
                Operations[op_index].OperationGetTexFormula(node, p_in_buffer_prt);
            else
                printf("unknown operation %d\n", node->value.operation);
            break;
        }

        default:
            printf("unknown node kind %d\n", node->kind);
            break;
    }
}


void ToStrDouble(double number, char* str_number) {
    assert(str_number != NULL);

    sprintf(str_number, "%d{.}%.2d", (int)number, (int)(number * 100) % 100); // TODO def accuracy
}
