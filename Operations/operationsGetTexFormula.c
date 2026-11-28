void AddGetTexFormula(Tree_node_t* node, char** p_in_buffer_prt);
void SubGetTexFormula(Tree_node_t* node, char** p_in_buffer_prt);
void MulGetTexFormula(Tree_node_t* node, char** p_in_buffer_prt);
void DivGetTexFormula(Tree_node_t* node, char** p_in_buffer_prt);
void LnGetTexFormula(Tree_node_t* node, char** p_in_buffer_prt);
void SinGetTexFormula(Tree_node_t* node, char** p_in_buffer_prt);
void CosGetTexFormula(Tree_node_t* node, char** p_in_buffer_prt);


void AddGetTexFormula(Tree_node_t* node, char** p_in_buffer_prt) {
    assert(node != NULL); assert(p_in_buffer_prt != NULL); assert(*p_in_buffer_prt != NULL);

    if ((node->left_branch != NULL) && (node->right_branch != NULL)) {
        *p_in_buffer_prt += sprintf(*p_in_buffer_prt, "(");
        GetTexFormula(node->left_branch, p_in_buffer_prt);
        *p_in_buffer_prt += sprintf(*p_in_buffer_prt, " + ");
        GetTexFormula(node->right_branch, p_in_buffer_prt);
        *p_in_buffer_prt += sprintf(*p_in_buffer_prt, ")");
    }
    else
        printf("too few operands for add/sub or its type is incorrect\n");
}

void SubGetTexFormula(Tree_node_t* node, char** p_in_buffer_prt) {
    assert(node != NULL); assert(p_in_buffer_prt != NULL); assert(*p_in_buffer_prt != NULL);

    if ((node->left_branch != NULL) && (node->right_branch != NULL)) {
        *p_in_buffer_prt += sprintf(*p_in_buffer_prt, "(");
        GetTexFormula(node->left_branch, p_in_buffer_prt);
        *p_in_buffer_prt += sprintf(*p_in_buffer_prt, " - ");
        GetTexFormula(node->right_branch, p_in_buffer_prt);
        *p_in_buffer_prt += sprintf(*p_in_buffer_prt, ")");
    }
    else
        printf("too few operands for add/sub or its type is incorrect\n");
}

void MulGetTexFormula(Tree_node_t* node, char** p_in_buffer_prt) {
    assert(node != NULL); assert(p_in_buffer_prt != NULL); assert(*p_in_buffer_prt != NULL);

    if ((node->left_branch != NULL) && (node->right_branch != NULL)) {
        *p_in_buffer_prt += sprintf(*p_in_buffer_prt, "(");
        GetTexFormula(node->left_branch, p_in_buffer_prt);
        *p_in_buffer_prt += sprintf(*p_in_buffer_prt, " \\cdot ");
        GetTexFormula(node->right_branch, p_in_buffer_prt);
        *p_in_buffer_prt += sprintf(*p_in_buffer_prt, ")");
    }
    else
        printf("too few operands for mul or its type is incorrect\n");
}

void DivGetTexFormula(Tree_node_t* node, char** p_in_buffer_prt) {
    assert(node != NULL); assert(p_in_buffer_prt != NULL); assert(*p_in_buffer_prt != NULL);

    if ((node->left_branch != NULL) && (node->right_branch != NULL)) {
        *p_in_buffer_prt += sprintf(*p_in_buffer_prt, "\\frac{");
        GetTexFormula(node->left_branch, p_in_buffer_prt);
        *p_in_buffer_prt += sprintf(*p_in_buffer_prt, "}{");
        GetTexFormula(node->right_branch, p_in_buffer_prt);
        *p_in_buffer_prt += sprintf(*p_in_buffer_prt, "}");
    }
    else
        printf("too few operands for div or its type is incorrect\n");
}

void LnGetTexFormula(Tree_node_t* node, char** p_in_buffer_prt) {
    assert(node != NULL); assert(p_in_buffer_prt != NULL); assert(*p_in_buffer_prt != NULL);

    if ((node->left_branch == NULL) && (node->right_branch != NULL)) {
        *p_in_buffer_prt += sprintf(*p_in_buffer_prt, "\\ln(");
        GetTexFormula(node->right_branch, p_in_buffer_prt);
        *p_in_buffer_prt += sprintf(*p_in_buffer_prt, ")");
    }
    else
        printf("wrong count of operands for ln or its type is incorrect\n");
}

void SinGetTexFormula(Tree_node_t* node, char** p_in_buffer_prt) {
    assert(node != NULL); assert(p_in_buffer_prt != NULL); assert(*p_in_buffer_prt != NULL);

    if ((node->left_branch == NULL) && (node->right_branch != NULL)) {
        *p_in_buffer_prt += sprintf(*p_in_buffer_prt, "\\sin(");
        GetTexFormula(node->right_branch, p_in_buffer_prt);
        *p_in_buffer_prt += sprintf(*p_in_buffer_prt, ")");
    }
    else
        printf("wrong count of operands for sin or its type is incorrect\n");
}

void CosGetTexFormula(Tree_node_t* node, char** p_in_buffer_prt) {
    assert(node != NULL); assert(p_in_buffer_prt != NULL); assert(*p_in_buffer_prt != NULL);

    if ((node->left_branch == NULL) && (node->right_branch != NULL)) {
        *p_in_buffer_prt += sprintf(*p_in_buffer_prt, "\\cos(");
        GetTexFormula(node->right_branch, p_in_buffer_prt);
        *p_in_buffer_prt += sprintf(*p_in_buffer_prt, ")");
    }
    else
        printf("wrong count of operands cos ln or its type is incorrect\n");
}
