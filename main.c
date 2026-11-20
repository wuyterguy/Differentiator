#include "Tree.c"

#define DATA_FILE_NAME "differentiator_data.txt"

struct Operation_t {
    Operation_number_t operation_number;
    const char* operation_designation;
    Tree_node_t* (*OperationDiff)(Tree_t*, Tree_node_t*);
};

Tree_node_t* Diff(Tree_t* new_tree, Tree_node_t* node);

Tree_node_t* Copy(Tree_t* new_tree, Tree_node_t* node);

Tree_node_t* AddDiff(Tree_t* new_tree, Tree_node_t* node);

Tree_node_t* SubDiff(Tree_t* new_tree, Tree_node_t* node);

Tree_node_t* MulDiff(Tree_t* new_tree, Tree_node_t* node);

Tree_node_t* DivDiff(Tree_t* new_tree, Tree_node_t* node);

Tree_node_t* LnDiff(Tree_t* new_tree, Tree_node_t* node);

Tree_node_t* SinDiff(Tree_t* new_tree, Tree_node_t* node);

Tree_node_t* CosDiff(Tree_t* new_tree, Tree_node_t* node);

static Operation_t Operations[] = {
    {ADD, "+",   &AddDiff},
    {SUB, "-",   &SubDiff},
    {MUL, "*",   &MulDiff},
    {DIV, "/",   &DivDiff},
    {LN,  "ln",  &LnDiff},
    {SIN, "sin", &SinDiff},
    {COS, "cos", &CosDiff},
};

#define NEW_TREE new_tree // must be named as one in Diff() // STUB
#define NODE node // must be named as one in Diff()

#define _NUM(value)\
    DCLNode(NEW_TREE, NUM, {.number = value}, NULL, NULL)
#define _VAR(value)\
    DCLNode(NEW_TREE, VAR, {.variable = #value[0]}, NULL, NULL)
#define _ADD(left_branch, right_branch)\
    DCLNode(NEW_TREE, OP, {.operation = ADD}, left_branch, right_branch)
#define _SUB(left_branch, right_branch)\
    DCLNode(NEW_TREE, OP, {.operation = SUB}, left_branch, right_branch)
#define _MUL(left_branch, right_branch)\
    DCLNode(NEW_TREE, OP, {.operation = MUL}, left_branch, right_branch)
#define _DIV(left_branch, right_branch)\
    DCLNode(NEW_TREE, OP, {.operation = DIV}, left_branch, right_branch)
#define _LN(right_branch)\
    DCLNode(NEW_TREE, OP, {.operation = LN}, NULL, right_branch)
#define _SIN(right_branch)\
    DCLNode(NEW_TREE, OP, {.operation = SIN}, NULL, right_branch)
#define _COS(right_branch)\
    DCLNode(NEW_TREE, OP, {.operation = COS}, NULL, right_branch)
#define _DL\
    Diff(NEW_TREE, NODE->left_branch)
#define _DR\
    Diff(NEW_TREE, NODE->right_branch)
#define _CL\
    Copy(NEW_TREE, NODE->left_branch)
#define _CR\
    Copy(NEW_TREE, NODE->right_branch)

Tree_node_t* Copy(Tree_t* new_tree, Tree_node_t* node);

Tree_node_t* DCLNode(Tree_t* new_tree, Node_kind_t node_kind, Tree_type_t value,
                     Tree_node_t* left_branch, Tree_node_t* right_branch);


int main() {
    Tree_t* origin_tree = TreeInit();
    Tree_t* new_tree = TreeInit();

    #undef NEW_TREE
    #define NEW_TREE origin_tree
    (void)_MUL(_VAR(y),_VAR(x));
    #undef NEW_TREE
    #define NEW_TREE new_tree

    TreeGraphicDump(origin_tree, "origin tree");

    Diff(new_tree, origin_tree->root);
    TreeGraphicDump(new_tree, "new tree");

    TreeDestroy(origin_tree);
    TreeDestroy(new_tree);

    return 0;
}


Tree_node_t* Diff(Tree_t* new_tree, Tree_node_t* node) {
    assert(new_tree != NULL); assert(node != NULL);

    switch (node->kind) {
        case NUM:
            return _NUM(0);
            break;
        case VAR:
            if (node->value.variable == 'x')
                return _NUM(1);
            else
                return _NUM(0);
            break;

        case OP:
            for (short int op_index = 0; op_index < (sizeof(Operations) / sizeof(Operation_t));
                 op_index++) {
                if (Operations[op_index].operation_number == node->value.operation)
                    return Operations[op_index].OperationDiff(new_tree, node);
            }

            printf("unknown operation %d\n", node->value.operation);
            return NULL;

        default:
            return NULL;
            break;
    }
}

Tree_node_t* AddDiff (Tree_t* new_tree, Tree_node_t* node) {
    assert(new_tree != NULL);

    return _ADD(_DL, _DR);
}

Tree_node_t* SubDiff (Tree_t* new_tree, Tree_node_t* node) {
    assert(new_tree != NULL);

    return _SUB(_DL, _DR);
}

Tree_node_t* MulDiff (Tree_t* new_tree, Tree_node_t* node) {
    assert(new_tree != NULL);

    return _ADD(_MUL(_DL, _CR), _MUL(_CL, _DR));
}

Tree_node_t* DivDiff (Tree_t* new_tree, Tree_node_t* node) {
    assert(new_tree != NULL);

    return _DIV(_SUB(_MUL(_DL, _CR), _MUL(_CL, _DR)), _MUL(_CR, _CR));
}

Tree_node_t* LnDiff (Tree_t* new_tree, Tree_node_t* node) {
    assert(new_tree != NULL);

    return _DIV(_DR, _CR);
}

Tree_node_t* SinDiff (Tree_t* new_tree, Tree_node_t* node) {
    assert(new_tree != NULL);

    return _COS(_CR);
}

Tree_node_t* CosDiff (Tree_t* new_tree, Tree_node_t* node) {
    assert(new_tree != NULL);

    return _MUL(_NUM(-1), _SIN(_CR));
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
