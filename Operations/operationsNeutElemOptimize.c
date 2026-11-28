Neut_elem_report_t AddSubNeutElemOptimize(Tree_t* tree, Tree_node_t** node);
Neut_elem_report_t MulNeutElemOptimize(Tree_t* tree, Tree_node_t** node);
Neut_elem_report_t DivNeutElemOptimize(Tree_t* tree, Tree_node_t** node);
Neut_elem_report_t LnNeutElemOptimize(Tree_t* tree, Tree_node_t** node);
Neut_elem_report_t SinNeutElemOptimize(Tree_t* tree, Tree_node_t** node);
Neut_elem_report_t CosNeutElemOptimize(Tree_t* tree, Tree_node_t** node);


Neut_elem_report_t AddSubNeutElemOptimize(Tree_t* tree, Tree_node_t** branch) {
    assert(tree != NULL); assert(branch != NULL);
    assert(*branch != NULL); // important

    if (((*branch)->left_branch != NULL) && ((*branch)->right_branch != NULL)) {
        if (((*branch)->left_branch->kind == NUM) && ((*branch)->left_branch->value.number == 0)) {
            KeepRightBranch(tree, branch);
            return NEUT_ELEM_SUCCESS;
        }

        if (((*branch)->right_branch->kind == NUM) && ((*branch)->right_branch->value.number == 0)) {
            KeepLeftBranch(tree, branch);
            return NEUT_ELEM_SUCCESS;
        }
    }
    else {
        printf("too few operands for add/sub or its type is incorrect\n");
        return NEUT_ELEM_INCORRECT_INPUT;
    }

    return NEUT_ELEM_SUCCESS;
}

Neut_elem_report_t MulNeutElemOptimize(Tree_t* tree, Tree_node_t** branch) {
    assert(tree != NULL); assert(branch != NULL);
    assert(*branch != NULL); // important

    if (((*branch)->left_branch != NULL) && ((*branch)->right_branch != NULL)) {
        if ((*branch)->left_branch->kind == NUM) {
            if ((*branch)->left_branch->value.number == 1) {
                KeepRightBranch(tree, branch);
                return NEUT_ELEM_SUCCESS;
            }

            if ((*branch)->left_branch->value.number == 0) {
                KeepLeftBranch(tree, branch);
                return NEUT_ELEM_SUCCESS;
            }
        }

        if ((*branch)->right_branch->kind == NUM) {
            if ((*branch)->right_branch->value.number == 1) {
                KeepLeftBranch(tree, branch);
                return NEUT_ELEM_SUCCESS;
            }

            if ((*branch)->right_branch->value.number == 0) {
                KeepRightBranch(tree, branch);
                return NEUT_ELEM_SUCCESS;
            }
        }
    }
    else {
        printf("too few operands for mul or its type is incorrect\n");
        return NEUT_ELEM_INCORRECT_INPUT;
    }

    return NEUT_ELEM_SUCCESS;
}

Neut_elem_report_t DivNeutElemOptimize(Tree_t* tree, Tree_node_t** branch) {
    assert(tree != NULL); assert(branch != NULL);
    assert(*branch != NULL); // important

    if (((*branch)->left_branch != NULL) && ((*branch)->right_branch != NULL)) {
        if ((*branch)->right_branch->kind == NUM) {
            if ((*branch)->right_branch->value.number == 0) {
                printf("division by zero\n");
                return NEUT_ELEM_INCORRECT_INPUT;
            }

            if ((*branch)->right_branch->value.number == 1) {
                KeepLeftBranch(tree, branch);
                return NEUT_ELEM_SUCCESS;
            }
        }

        if (((*branch)->left_branch->kind == NUM) && ((*branch)->left_branch->value.number == 0)) {
            KeepLeftBranch(tree, branch);
            return NEUT_ELEM_SUCCESS;
        }
    }
    else {
        printf("too few operands for div or its type is incorrect\n");
        return NEUT_ELEM_INCORRECT_INPUT;
    }

    return NEUT_ELEM_SUCCESS;
}

Neut_elem_report_t LnNeutElemOptimize(Tree_t* tree, Tree_node_t** branch) {
    assert(tree != NULL); assert(branch != NULL);
    assert(*branch != NULL); // important

    if (((*branch)->left_branch == NULL) && ((*branch)->right_branch != NULL)) {
        if ((*branch)->right_branch->kind == NUM) {
            if ((*branch)->right_branch->value.number <= 0) {
                printf("not positive number as operand of ln\n");
                return NEUT_ELEM_INCORRECT_INPUT;
            }

            if ((*branch)->right_branch->value.number == 1) {
                ReplaceNodeByNum(tree, branch, 0);
                return NEUT_ELEM_SUCCESS;
            }
        }
    }
    else {
        printf("wrong count of operands for ln or its type is incorrect\n");
        return NEUT_ELEM_INCORRECT_INPUT;
    }

    return NEUT_ELEM_SUCCESS;
}

Neut_elem_report_t SinNeutElemOptimize(Tree_t* tree, Tree_node_t** branch) {
    assert(tree != NULL); assert(branch != NULL);
    assert(*branch != NULL); // important

    if (((*branch)->left_branch == NULL) && ((*branch)->right_branch != NULL)) {
        if (((*branch)->right_branch->kind == NUM) && ((*branch)->right_branch->value.number == 0)) {
            KeepRightBranch(tree, branch);
            return NEUT_ELEM_SUCCESS;
        }
    }
    else {
        printf("wrong count of operands for sin or its type is incorrect\n");
        return NEUT_ELEM_INCORRECT_INPUT;
    }

    return NEUT_ELEM_SUCCESS;
}

Neut_elem_report_t CosNeutElemOptimize(Tree_t* tree, Tree_node_t** branch) {
    assert(tree != NULL); assert(branch != NULL);
    assert(*branch != NULL); // important

    if (((*branch)->left_branch == NULL) && ((*branch)->right_branch != NULL)) {
        if (((*branch)->right_branch->kind == NUM) && ((*branch)->right_branch->value.number == 0)) {
            ReplaceNodeByNum(tree, branch, 1);
            return NEUT_ELEM_SUCCESS;
        }
    }
    else {
        printf("wrong count of operands cos ln or its type is incorrect\n");
        return NEUT_ELEM_INCORRECT_INPUT;
    }

    return NEUT_ELEM_SUCCESS;
}
