Calc_const_report_t AddCalcConstOptimize(Tree_t* tree, Tree_node_t** node);
Calc_const_report_t SubCalcConstOptimize(Tree_t* tree, Tree_node_t** node);
Calc_const_report_t MulCalcConstOptimize(Tree_t* tree, Tree_node_t** node);
Calc_const_report_t DivCalcConstOptimize(Tree_t* tree, Tree_node_t** node);
Calc_const_report_t LnCalcConstOptimize(Tree_t* tree, Tree_node_t** node);
Calc_const_report_t SinCalcConstOptimize(Tree_t* tree, Tree_node_t** node);
Calc_const_report_t CosCalcConstOptimize(Tree_t* tree, Tree_node_t** node);


Calc_const_report_t AddCalcConstOptimize(Tree_t* tree, Tree_node_t** branch) {
    assert(tree != NULL); assert(branch != NULL);
    assert(*branch != NULL); // important

    if (((*branch)->left_branch != NULL) && ((*branch)->right_branch != NULL)) {
        if (((*branch)->left_branch->kind == NUM) && ((*branch)->right_branch->kind == NUM)) {
            ReplaceNodeByNum(tree, branch, (*branch)->left_branch->value.number +
                                           (*branch)->right_branch->value.number);
            return CONSTANT;
        }
    }
    else {
        printf("too few operands for add/sub or its type is incorrect\n");
        return CALC_CONST_INCORRECT_INPUT;
    }

    return VARIABLE;
}

Calc_const_report_t SubCalcConstOptimize(Tree_t* tree, Tree_node_t** branch) {
    assert(tree != NULL); assert(branch != NULL);
    assert(*branch != NULL); // important

    if (((*branch)->left_branch != NULL) && ((*branch)->right_branch != NULL)) {
        if (((*branch)->left_branch->kind == NUM) && ((*branch)->right_branch->kind == NUM)) {
            ReplaceNodeByNum(tree, branch, (*branch)->left_branch->value.number -
                                           (*branch)->right_branch->value.number);
            return CONSTANT;
        }
    }
    else {
        printf("too few operands for add/sub or its type is incorrect\n");
        return CALC_CONST_INCORRECT_INPUT;
    }

    return VARIABLE;
}

Calc_const_report_t MulCalcConstOptimize(Tree_t* tree, Tree_node_t** branch) {
    assert(tree != NULL); assert(branch != NULL);
    assert(*branch != NULL); // important

    if (((*branch)->left_branch != NULL) && ((*branch)->right_branch != NULL)) {
        if (((*branch)->left_branch->kind == NUM) && ((*branch)->right_branch->kind == NUM)) {
            ReplaceNodeByNum(tree, branch, (*branch)->left_branch->value.number *
                                           (*branch)->right_branch->value.number);
            return CONSTANT;
        }
    }
    else {
        printf("too few operands for mul or its type is incorrect\n");
        return CALC_CONST_INCORRECT_INPUT;
    }

    return VARIABLE;
}

Calc_const_report_t DivCalcConstOptimize(Tree_t* tree, Tree_node_t** branch) {
    assert(tree != NULL); assert(branch != NULL);
    assert(*branch != NULL); // important

    if (((*branch)->left_branch != NULL) && ((*branch)->right_branch != NULL)) {
        if ((*branch)->right_branch->kind == NUM) {
            if ((*branch)->right_branch->value.number == 0) {
                printf("division by zero\n");
                return CALC_CONST_INCORRECT_INPUT;
            }

            if ((*branch)->right_branch->kind == NUM) {
                ReplaceNodeByNum(tree, branch, (*branch)->left_branch->value.number /
                                               (*branch)->right_branch->value.number);
                return CONSTANT;
            }
        }
    }
    else {
        printf("too few operands for div or its type is incorrect\n");
        return CALC_CONST_INCORRECT_INPUT;
    }

    return VARIABLE;
}

Calc_const_report_t LnCalcConstOptimize(Tree_t* tree, Tree_node_t** branch) {
    assert(tree != NULL); assert(branch != NULL);
    assert(*branch != NULL); // important

    if (((*branch)->left_branch == NULL) && ((*branch)->right_branch != NULL)) {
        if ((*branch)->right_branch->kind == NUM) {
            if ((*branch)->right_branch->value.number <= 0) {
                printf("not positive number as operand of ln\n");
                return CALC_CONST_INCORRECT_INPUT;
            }

            ReplaceNodeByNum(tree, branch, log((*branch)->right_branch->value.number));
            return CONSTANT;
        }
    }
    else {
        printf("wrong count of operands for ln or its type is incorrect\n");
        return CALC_CONST_INCORRECT_INPUT;
    }

    return VARIABLE;
}

Calc_const_report_t SinCalcConstOptimize(Tree_t* tree, Tree_node_t** branch) {
    assert(tree != NULL); assert(branch != NULL);
    assert(*branch != NULL); // important

    if (((*branch)->left_branch == NULL) && ((*branch)->right_branch != NULL)) {
        if ((*branch)->right_branch->kind == NUM) {
            ReplaceNodeByNum(tree, branch, sin((*branch)->right_branch->value.number));
            return CONSTANT;
        }
    }
    else {
        printf("wrong count of operands for sin or its type is incorrect\n");
        return CALC_CONST_INCORRECT_INPUT;
    }

    return VARIABLE;
}

Calc_const_report_t CosCalcConstOptimize(Tree_t* tree, Tree_node_t** branch) {
    assert(tree != NULL); assert(branch != NULL);
    assert(*branch != NULL); // important

    if (((*branch)->left_branch == NULL) && ((*branch)->right_branch != NULL)) {
        if ((*branch)->right_branch->kind == NUM) {
            ReplaceNodeByNum(tree, branch, cos((*branch)->right_branch->value.number));
            return CONSTANT;
        }
    }
    else {
        printf("wrong count of operands cos ln or its type is incorrect\n");
        return CALC_CONST_INCORRECT_INPUT;
    }

    return VARIABLE;
}
