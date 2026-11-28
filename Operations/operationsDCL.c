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
