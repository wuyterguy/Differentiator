Tree_node_t* AddDiff(Tree_t* new_tree, Tree_node_t* node);
Tree_node_t* SubDiff(Tree_t* new_tree, Tree_node_t* node);
Tree_node_t* MulDiff(Tree_t* new_tree, Tree_node_t* node);
Tree_node_t* DivDiff(Tree_t* new_tree, Tree_node_t* node);
Tree_node_t* LnDiff(Tree_t* new_tree, Tree_node_t* node);
Tree_node_t* SinDiff(Tree_t* new_tree, Tree_node_t* node);
Tree_node_t* CosDiff(Tree_t* new_tree, Tree_node_t* node);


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

    return _MUL(_DR, _COS(_CR));
}

Tree_node_t* CosDiff (Tree_t* new_tree, Tree_node_t* node) {
    assert(new_tree != NULL);

    return _MUL(_DR, _MUL(_NUM(-1), _SIN(_CR)));
}
