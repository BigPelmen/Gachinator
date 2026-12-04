#ifndef GYMINATOR_H
#define GYMINATOR_H

#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <ctype.h>
#include <math.h>
#include <stdarg.h>

// #define CUMMING_DUMP

#ifdef CUMMING_DUMP
    #define CUM_ON(...) __VA_ARGS__
#else
    #define CUM_ON(...)
#endif

#define VERBOSE_ERRORS

#ifdef VERBOSE_ERRORS
    #define V_ERRS(...) __VA_ARGS__
#else
    #define V_ERRS(...)
#endif

#define DEF_TREE_TYPE double

#ifdef DEF_TREE_TYPE
    typedef DEF_TREE_TYPE elem_tree_t;
#else
    #define DEFAULT_STACK_TYPE int
    typedef DEFAULT_STACK_TYPE elem_tree_t;
#endif // DEF_TREE_TYPE

typedef enum {
    OPERATION,
    CONST,
    VARIABLE,
} node_type_t;

typedef enum {
    ADD_F,
    MULT_F,
    SUB_F,
    DIV_F,
    POW_F,
    // LOG_F,
    LN_F,
    EXP_F,
    SIN_F,
    COS_F,
    UNKOWN_F,
} funcs_t;

typedef union {
    size_t var_ind;
    funcs_t func_type;
    elem_tree_t const_val;
} node_data_t;

typedef struct tree_node_t {
    tree_node_t *parent;
    tree_node_t *left_node;
    tree_node_t *right_node;
    node_type_t type;
    node_data_t data;
} tree_node_t;

typedef struct {
    tree_node_t base_node;
    int err;
} expression_t;

typedef struct {
    // const char *txt_name;
    // FILE *fp_txt;
    tree_node_t *root_node;
    size_t roots_amount;
    size_t depth;
    tree_node_t **nodes;
} full_tree_t;

typedef enum {
    NODE_HAS_VAL,
    NODE_IS_NULL,
    NODE_LOST_VAL,
    NODE_IS_LAST,
} read_node_info_t;

typedef enum {
    ADD_NOTHING = 0,
    ADD_NAME = 1,
    ADD_FILE = 1 << 1,
} stat_tree_t;

typedef enum {
    ENODE_OK,
    ENODE_CALLOC,
    ENODE_BRANCH_FILE_R,
} bin_node_err_t;

#define MAX_STR_SIZE 1023
#define GET_STR(___x___) #___x___
#define FORMAT_STR(___size___) "%" GET_STR(___size___) "[^}]"
#ifndef DATA_FORMAT_OUT
    #define DATA_FORMAT_OUT "%lg"
#endif
#ifndef DATA_FORMAT_IN
    #define DATA_FORMAT_IN "%lg"
#endif
#define DATA_DEFAULT_VAL 0.0
#define LEFT_BRACE_SYM '{'
#define RIGHT_BRACE_SYM '}'
#define END_NODE_SYM '#'
#define POISON_BYTE 0xAA
#define CMD_EXTRA_SYMBOLS_AMOUNT 128
#define ORIENTATION_VER "TB"
#define ORIENTATION_HOR "LR"
#ifndef NODE_COLOR
    #define NODE_COLOR "#a70000"
#endif
#ifndef NODE_END_FILL_COLOR
    #define NODE_END_FILL_COLOR "#e860a9"
#endif
#ifndef NODE_FILL_COLOR
    #define NODE_FILL_COLOR "#ff5142"
#endif
#ifndef NODE_CONNECTION_COLOR_YES
    #define NODE_CONNECTION_COLOR_YES "#1e8c00"
#endif
#ifndef NODE_CONNECTION_COLOR_NO
    #define NODE_CONNECTION_COLOR_NO "#00538b"
#endif
#ifndef NODE_FONT_SIZE
    #define NODE_FONT_SIZE 25
#endif
#ifndef NODESEP_VAL
    #define NODESEP_VAL 0.6
#endif
#ifndef RANKSEP_VAL
    #define RANKSEP_VAL 0.75
#endif
#ifndef SPLINES_TYPE
    #define SPLINES_TYPE "spline"
#endif
#ifndef FONT_SIZE
    #define FONT_SIZE 20
#endif
#ifndef LABEL_FONT
    #define LABEL_FONT "Verdana"
#endif
#ifndef NODE_SHAPE
    #define NODE_SHAPE "Mrecord"
#endif

static const char DFLT_PNG_NAME[] = "MyPng.png";
static const char DFLT_TXT_NAME[] = "MyTxt.txt";

typedef struct {
    size_t arr_ind;
    double value;
    char symbol;
} variable_struct_t;

static variable_struct_t VARIABLES_BY_NUM[] = {
    {.arr_ind = 0, .value = DATA_DEFAULT_VAL, .symbol = '$'},
    {.arr_ind = 1, .value = DATA_DEFAULT_VAL, .symbol = 'x'},
    {.arr_ind = 2, .value = DATA_DEFAULT_VAL, .symbol = 'y'},    
};

typedef struct {
    funcs_t func_name;
    const char *form;
    size_t args_amount;
} op_struct_t;

typedef struct {
    node_data_t val;
    read_node_info_t val_info;
    node_type_t type;
} got_node_info_t;

static const op_struct_t FUNCS_LIST[] = {
    {.func_name = ADD_F, .form = "+", .args_amount = 2},
    {.func_name = SUB_F, .form = "-", .args_amount = 2},
    {.func_name = MULT_F, .form = "*", .args_amount = 2},
    {.func_name = DIV_F, .form = "/", .args_amount = 2},
    {.func_name = POW_F, .form = "^", .args_amount = 2},
    {.func_name = LN_F, .form = "ln", .args_amount = 1},
    {.func_name = EXP_F, .form = "exp", .args_amount = 1},
    {.func_name = SIN_F, .form = "sin", .args_amount = 1},
    {.func_name = COS_F, .form = "cos", .args_amount = 1}
};

static const size_t VARS_BY_NUM_ARR_SIZE = sizeof(VARIABLES_BY_NUM) / sizeof(VARIABLES_BY_NUM[0]);
static const size_t FUNCS_ARR_SIZE = sizeof(FUNCS_LIST) / sizeof(FUNCS_LIST[0]);

#define DBL_EPS 1e-10
#define ROOT_NODE_NO_ASSERT_PTR (tree_node_t *)1

#define CLOSE_BRACE(fp) fprintf(fp, "%c\n", RIGHT_BRACE_SYM)

#define FREE(___ptr___, ___bytes_amount___) do { \
    if (___ptr___) { \
        memset(___ptr___, POISON_BYTE, ___bytes_amount___); \
        free(___ptr___), ___ptr___ = NULL; \
    } } while(0)

FILE *GetCheckedFile(const char *f_name, const char *f_mode);
void BranchPrint(FILE *fp, tree_node_t *node, size_t rank);
void AdjustPrintOneNode(FILE *fp, tree_node_t *node, size_t rank);
void ClearBranchNoUseIt(tree_node_t **node);
int DestroyBranch(tree_node_t **node);
tree_node_t *CreateNode(elem_tree_t val, node_type_t type);
tree_node_t *NewNode(node_type_t type, node_data_t val, tree_node_t *parent, tree_node_t *left, tree_node_t *right);
bin_node_err_t NodeLinkLeft(tree_node_t *parent_node, tree_node_t *new_node);
bin_node_err_t NodeLinkRight(tree_node_t *parent_node, tree_node_t *new_node);
bin_node_err_t NodeChangeVal(tree_node_t *node, elem_tree_t new_val, node_type_t new_type);
// void PreorderBranchPrint(FILE *fp, tree_node_t *node);
bin_node_err_t GetLeftBranchFile(const char *f_name, tree_node_t *parent_node);
bin_node_err_t GetRightBranchFile(const char *f_name, tree_node_t *parent_node);
tree_node_t *GetRootBranchFile(const char *f_name);
// int TreeStat(full_tree_t *tree_ptr, tree_node_t *root_node);
// size_t CountNodesBranch(tree_node_t *node);
// got_node_info_t CheckIfConst(const char *buf, size_t buf_size, read_node_info_t which_node);
tree_node_t *GetNodesFromFile(FILE *fp, tree_node_t *par_node);
bool CheckIfVariable(int sym, const char *buf, size_t buf_size);
size_t GetVariableNumBySym(int sym);
void SkipFileSpaces(FILE *fp);
tree_node_t *GetRootBranchFile(const char *f_name);
int SkipCloseBrace(FILE *fp);
funcs_t GetFuncFromStr(const char *buf);
const char *GetFuncNameByNum(funcs_t num);
void GraphBranch(FILE *fp, tree_node_t *node, const char *commentary);
void SetGlobalSettings(FILE *fp, const char *commentary);
const char *CrPngGraphLine(const char *txt_path, const char *png_path);
int StartGraphvizTxtCmd(const char *txt_path, const char *png_path);

int CopyNodeData(char *data_str, FILE *fp);
bool CheckIfConst(const char *buf, size_t buf_size, elem_tree_t *val);
got_node_info_t ParseNodeData(const char *str, size_t i, read_node_info_t which_node);
got_node_info_t GetReadNodeInfo(FILE *fp);

void LaTexDump(FILE *fp, tree_node_t *node);
tree_node_t *CopyBranch(tree_node_t *branch_root);
tree_node_t *NewDoubleArgNode(funcs_t op, tree_node_t *node_left, tree_node_t *node_right);
tree_node_t *Diff(tree_node_t *node);
tree_node_t *PowerDiff(tree_node_t *node);
elem_tree_t CalcBranch(tree_node_t *node);
bool FindVarBranch(tree_node_t *cur_node);
size_t GetFuncArgsAmount(funcs_t op_f);
tree_node_t *NewSingleArgNode(funcs_t op, tree_node_t *node_left);
tree_node_t *FillGotNode(FILE *fp, tree_node_t **cur_node, got_node_info_t *info);

const char *GetFuncNameByNum(funcs_t num) {
    for (size_t i = 0; i < FUNCS_ARR_SIZE; i++) {
        if (FUNCS_LIST[i].func_name == num) {
            return FUNCS_LIST[i].form;
        }
    }
    return GET_STR(UNKOWN_F);
}

expression_t *CreateEpression(tree_node_t *base_node) {
    assert(base_node);

    expression_t *res = (expression_t *)calloc(1, sizeof(expression_t));
    if (res == NULL) {
        return NULL;
    }
    res->base_node.left_node = base_node;
    res->err = ENODE_OK;
    return res;
}

expression_t *GetDiffExpression(expression_t *old_expression) {
    assert(old_expression);

    expression_t *res = (expression_t *)calloc(1, sizeof(expression_t));
    if (res == NULL) {
        return NULL;
    }
    res->base_node.left_node = Diff(old_expression->base_node.left_node);
    res->err = old_expression->err;
    return res;
}

int DestroyExpression(expression_t **xprssn) {
    assert(xprssn);
    assert(*xprssn);

    DestroyBranch(&((*xprssn)->base_node.left_node));
    FREE((*xprssn), sizeof(expression_t));
    return errno;
}

// tree_node_t *SimplifyTree(tree_node_t *cur_node) {
//     assert(cur_node);
//     assert(cur_node != ROOT_NODE_NO_ASSERT_PTR);

//     if (cur_node->left_node != NULL) {
//         cur_node->left_node = SimplifyTree(cur_node->left_node);
//         if (cur_node->left_node != NULL) {
//             cur_node->left_node->parent = cur_node;
//         }
//     }
//     if (cur_node->right_node != NULL) {
//         cur_node->right_node = SimplifyTree(cur_node->right_node);
//         if (cur_node->right_node != NULL) {
//             cur_node->right_node->parent = cur_node;
//         }
//     }
//     if (cur_node->type != OPERATION) {
//         return cur_node;
//     }

//     size_t args_amount = GetFuncArgsAmount(cur_node->data.func_type);
    
//     // switch (cur_node->type) {
//     // case OPERATION:
//     //     if (args_amount == 1) {
//     //         if (cur_node->left_node != NULL) {
//     //             return SimplifyTree(cur_node->left_node);
//     //         }
//     //     }
//     //     if (args_amount == 2) {
//     //         if (cur_node->left_node != NULL) {
//     //             return SimplifyTree(cur_node->left_node);
//     //         }
//     //         if (cur_node->right_node != NULL) {
//     //             return SimplifyTree(cur_node->right_node);
//     //         }
//     //     }
//     //     return NULL;
//     // case VARIABLE:
//     //     return NULL;
//     // case CONST:
//     //     return _NUM(cur_node->data.const_val);
//     // default:
//     //     break;
//     // }
//     // if (cur_node->type == OPERATION) {
//     //     if (args_amount == 1) {
//     //         if (cur_node->left_node != NULL) {
//     //             return SimplifyTree(cur_node->left_node);
//     //         }
//     //     }
//     //     if (args_amount == 2) {
//     //         if (cur_node->left_node != NULL) {
//     //             return SimplifyTree(cur_node->left_node);
//     //         }
//     //         if (cur_node->right_node != NULL) {
//     //             return SimplifyTree(cur_node->right_node);
//     //         }
//     //     }
//     // }
//     // if (cur_node->type == VAR)
//     // if (cur_node->left_node != NULL) {
//     //     return SimplifyTree(cur_node->left_node);
//     // }
//     // if (cur_node->type == CONST) {
//     //     return cur_node->data.const_val;
//     // }
//     // return NULL;
// }

// static const elem_tree_t NEUTRAL_ADD = 0;
// static const elem_tree_t NEUTRAL_MULT = 1;

// tree_node_t *SimplifyDoubleArgF(tree_node_t *cur_node) {
//     assert(cur_node);

//     tree_node_t *res_node = NULL;
//     if (!FindVarBranch(cur_node)) {
//         res_node = NewNode(CONST, (node_data_t){.const_val = CalcBranch(cur_node)}, 
//             cur_node->parent, NULL, NULL);
//         DestroyBranch(&cur_node);
//         return res_node;
//     }
//     bool l_not_null = (cur_node->left_node != NULL), r_not_null = (cur_node->right_node != NULL);
//     bool l_const = (l_not_null) ? (cur_node->left_node->type == CONST) : false;
//     bool r_const = (r_not_null) ? (cur_node->right_node->type == CONST) : false;
//     switch (cur_node->data.func_type) {
//     case ADD_F:
//         if (l_const && fabs(cur_node->left_node->data.const_val) <= DBL_EPS) {
//             return RelinkRightBranch(&cur_node);
//         }
//         else if (r_const && fabs(cur_node->right_node->data.const_val) <= DBL_EPS) {
//             return RelinkLeftBranch(&cur_node);
//         }
//         break;
//     case MULT_F:
//         if (l_const && fabs(cur_node->left_node->data.const_val - NEUTRAL_MULT) <= DBL_EPS) {
//             return RelinkRightBranch(&cur_node);
//         }
//         else if (r_const && fabs(cur_node->right_node->data.const_val - NEUTRAL_MULT) <= DBL_EPS) {
//             return RelinkLeftBranch(&cur_node);
//         }
//         break;
    
//     default:
//         break;
//     }
//     if (cur_node->left_node != NULL) {

//     }
// }

tree_node_t *RelinkLeftBranch(tree_node_t **cur_node) {
    assert(cur_node);
    assert(*cur_node);

    tree_node_t *res_node = (*cur_node)->right_node;
    if (res_node != NULL) {
        res_node->parent = (*cur_node)->parent;
    }
    (*cur_node)->right_node = NULL, (*cur_node)->parent = NULL;
    DestroyBranch(cur_node);
    return res_node;
}

tree_node_t *RelinkRightBranch(tree_node_t **cur_node) {
    assert(cur_node);
    assert(*cur_node);

    tree_node_t *res_node = (*cur_node)->left_node;
    if (res_node != NULL) {
        res_node->parent = (*cur_node)->parent;
    }
    (*cur_node)->left_node = NULL, (*cur_node)->left_node = NULL;
    DestroyBranch(cur_node);
    return res_node;
}

// int TreeStat(full_tree_t *tree_ptr, tree_node_t *root_node) {
//     assert(root_node);

//     tree_ptr->root_node = root_node;
//     tree_ptr->depth = GetBranchDepth(root_node);
//     tree_ptr->roots_amount = CountNodesBranch(root_node);
//     if (tree_ptr->nodes != NULL) {
//         free(tree_ptr->nodes), tree_ptr->nodes = NULL;
//     }
//     tree_ptr->nodes = (tree_node_t **)calloc(tree_ptr->roots_amount, sizeof(tree_node_t *));
//     if (tree_ptr->nodes == NULL) {
//         return errno;
//     }
//     return errno;
// }

// size_t CountNodesBranch(tree_node_t *node) {
//     assert(node);

//     return 1 + ((node->left_node != NULL) ? CountNodesBranch(node->left_node) : 0) + 
//         ((node->right_node != NULL) ? CountNodesBranch(node->right_node) : 0);
// }

tree_node_t *CreateNode(elem_tree_t val, node_type_t type) {

    tree_node_t *new_node = (tree_node_t *)calloc(1, sizeof(tree_node_t));
    if (new_node == NULL) {
        V_ERRS(fprintf(stderr, "FAILED memory allocation of a new node\n");)
        return NULL;
    }
    new_node->parent = NULL;
    new_node->type = type;
    switch (type) {
    case CONST:
        new_node->data.const_val = val;
        break;
    case VARIABLE:
        new_node->data.var_ind = (size_t)val;
        break;
    case OPERATION:
        new_node->data.func_type = (funcs_t)val;
        break;
    };
    new_node->left_node = NULL;
    new_node->right_node = NULL;
    return new_node;
}

tree_node_t *NewNode(node_type_t type, node_data_t val, tree_node_t *parent, tree_node_t *left, tree_node_t *right) {
    tree_node_t *new_node = (tree_node_t *)calloc(1, sizeof(tree_node_t));
    if (new_node == NULL) {
        V_ERRS(fprintf(stderr, "FAILED memory allocation of a new node\n");)
        return NULL;
    }
    if (left != NULL) {
        left->parent = new_node;
    }
    if (right != NULL) {
        right->parent = new_node;
    }
    new_node->parent = parent;
    new_node->type = type;
    new_node->data = val;
    new_node->left_node = left;
    new_node->right_node = right;
    return new_node;
}

bin_node_err_t NodeLinkLeft(tree_node_t *parent_node, tree_node_t *new_node) {
    assert(parent_node);

    if (new_node != NULL) {
        new_node->parent = parent_node;
        if (parent_node->left_node != NULL) {
            DestroyBranch(&(parent_node->left_node));
        }
    }
    parent_node->left_node = new_node;
    return ENODE_OK;
}

bin_node_err_t NodeLinkRight(tree_node_t *parent_node, tree_node_t *new_node) {
    assert(parent_node);

    if (new_node != NULL) {
        new_node->parent = parent_node;
        if (parent_node->right_node != NULL) {
            DestroyBranch(&(parent_node->right_node));
        }
    }
    parent_node->right_node = new_node;
    return ENODE_OK;
}

bin_node_err_t NodeChangeVal(tree_node_t *node, elem_tree_t new_val, node_type_t new_type) {
    assert(node);

    switch (new_type) {
    case CONST:
        node->data.const_val = new_val;
        break;
    case VARIABLE:
        node->data.var_ind = (size_t)new_val;
        break;
    case OPERATION:
        node->data.func_type = (funcs_t)new_val;
        break;
    };
    return ENODE_OK;
}

void ClearBranchNoUseIt(tree_node_t **node) {
    assert(node);
    assert(*node);

    
    if ((*node)->left_node) {
        ClearBranchNoUseIt(&((*node)->left_node));
    }
    if ((*node)->right_node) {
        ClearBranchNoUseIt(&((*node)->right_node));
    }
    
    FREE((*node), sizeof(tree_node_t));
}

int DestroyBranch(tree_node_t **node) {
    assert(node);
    assert(*node);

    tree_node_t *tmp_node = (*node);
    if (tmp_node->parent && tmp_node->parent != ROOT_NODE_NO_ASSERT_PTR) {
        if (tmp_node->parent->left_node == *node) {
            tmp_node->parent->left_node = NULL;
        }
        else {
            if (tmp_node->parent->right_node == *node) {
                tmp_node->parent->right_node = NULL;
            }
        }
    }
    
    ClearBranchNoUseIt(&tmp_node);
    (*node) = NULL;
    return errno;
}

FILE *GetCheckedFile(const char *f_name, const char *f_mode) {
    assert(f_name);
    assert(f_mode);

    FILE *fp = fopen(f_name, f_mode);
    if (fp == NULL) {
        V_ERRS(fprintf(stderr, "File %s in %s mode has not been opened or created\n", f_name, f_mode);
        fprintf(stderr, "%d: %s\n", errno, strerror(errno));)
        return NULL;
    }
    return fp;
}

void GraphBranch(FILE *fp, tree_node_t *node, const char *commentary) {
    assert(fp);
    assert(node);

    SetGlobalSettings(fp, commentary);
    BranchPrint(fp, node, 1);
    CLOSE_BRACE(fp);
}

void SetGlobalSettings(FILE *fp, const char *commentary) {
    assert(fp);
    assert(commentary);

    fprintf(fp, "digraph G {\n");
    fprintf(fp, "nodesep=%lg;\n", NODESEP_VAL);
    fprintf(fp, "splines=" SPLINES_TYPE ";\n");
    fprintf(fp, "ranksep=%lg;\n", RANKSEP_VAL);
    if (strlen(commentary)) {
        fprintf(fp, "label=\"%s\"; labelloc=\"t\"; fontsize=%d; fontname=\""
            LABEL_FONT "\";\n", commentary, FONT_SIZE);
    }
    fprintf(fp, "rankdir=%s;\n", ORIENTATION_VER);
    fprintf(fp, "node [shape=" NODE_SHAPE ", color=\"" NODE_COLOR "\", penwidth=5.0, "
        "style=filled, fillcolor=\"" NODE_FILL_COLOR "\", fontsize=%d, fontname=\"Helvetica-Bold\"];\n", NODE_FONT_SIZE);
}

void BranchPrint(FILE *fp, tree_node_t *node, size_t rank) {
    assert(fp);
    assert(node);

    AdjustPrintOneNode(fp, node, rank);
    if (node->left_node) {
        fprintf(fp, "son%p:" CUM_ON("left:") "sw -> son%p:" CUM_ON("parent:") "n [weight=1, penwidth=2.5, color=\"" 
            NODE_CONNECTION_COLOR_YES "\"];\n", node, node->left_node);
        BranchPrint(fp, node->left_node, rank + 1);
    }
    if (node->right_node) {
        fprintf(fp, "son%p:" CUM_ON("right:") "se -> son%p:" CUM_ON("parent:") "n [weight=1, penwidth=2.5, color=\"" 
            NODE_CONNECTION_COLOR_NO "\"];\n", node, node->right_node);
        BranchPrint(fp, node->right_node, rank + 1);
    }
}

void AdjustPrintOneNode(FILE *fp, tree_node_t *node, size_t rank) {
    assert(fp);
    assert(node);

    switch (node->type) {
    case CONST:
        fprintf(fp, "son%p [label=\"{" CUM_ON("<parent> parent = %p | self = %p | {type = %d (" GET_STR(CONST) ") | data = ") "%lg" 
            CUM_ON("} | {<left> left = %p | <right> right = %p}") "}\", fillcolor=\"" NODE_END_FILL_COLOR "\"];\n", 
            node, CUM_ON(node->parent, node, (int)node->type, ) node->data.const_val CUM_ON(, node->left_node, node->right_node));
        break;
    case VARIABLE:
        fprintf(fp, "son%p [label=\"{" CUM_ON("<parent> parent = %p | self = %p | {type = %d (" GET_STR(VARIABLE) ") | data = ") "%c" 
            CUM_ON("} | {<left> left = %p | <right> right = %p}") "}\", fillcolor=\"" NODE_END_FILL_COLOR "\"];\n", 
            node, CUM_ON(node->parent, node, (int)node->type, ) VARIABLES_BY_NUM[node->data.var_ind].symbol CUM_ON(, node->left_node, node->right_node));
        break;
    case OPERATION:
        fprintf(fp, "son%p [label=\"{" CUM_ON("<parent> parent = %p | self = %p | {type = %d (" GET_STR(OPERATION) ") | data = ") "%s" 
            CUM_ON("} | {<left> left = %p | <right> right = %p}") "}\", fillcolor=\"" NODE_END_FILL_COLOR "\"];\n", 
            node, CUM_ON(node->parent, node, (int)node->type, ) GetFuncNameByNum(node->data.func_type) CUM_ON(, node->left_node, node->right_node));
        break;
    };
    fprintf(fp, "subgraph level_%llu { { rank=same; son%p; } }\n", rank, node);
}

bin_node_err_t GetLeftBranchFile(const char *f_name, tree_node_t *parent_node) {
    assert(f_name);
    assert(parent_node);

    if (parent_node->left_node != NULL) {
        DestroyBranch(&(parent_node->left_node));
    }
    FILE *fp = GetCheckedFile(f_name, "r");
    if (fp == NULL) {
        V_ERRS(fprintf(stderr, "File %s was not opened in \"r\" mode\n", f_name);) \
        return ENODE_BRANCH_FILE_R;
    }
    parent_node->left_node = GetNodesFromFile(fp, parent_node);
    fclose(fp);
    return ENODE_OK;
}

bin_node_err_t GetRightBranchFile(const char *f_name, tree_node_t *parent_node) {
    assert(f_name);
    assert(parent_node);

    if (parent_node->right_node != NULL) {
        DestroyBranch(&(parent_node->right_node));
    }
    FILE *fp = GetCheckedFile(f_name, "r");
    if (fp == NULL) {
        V_ERRS(fprintf(stderr, "File %s was not opened in \"r\" mode\n", f_name);) \
        return ENODE_BRANCH_FILE_R;
    }
    parent_node->right_node = GetNodesFromFile(fp, parent_node);
    fclose(fp);
    return ENODE_OK;
}

int CopyNodeData(char *data_str, FILE *fp) {
    assert(data_str);
    assert(fp);

    int sym = '\0';
    size_t i = 0;
    while ((sym = fgetc(fp)) != RIGHT_BRACE_SYM && sym != LEFT_BRACE_SYM && i < MAX_STR_SIZE - 1 && sym != EOF) {
        data_str[i++] = sym;
    }
    if (sym != EOF) {
        ungetc(sym, fp);
    }
    return sym;
}

bool CheckIfConst(const char *buf, size_t buf_size, elem_tree_t *val) {
    assert(buf);

    int read_syms = 0;
    if (sscanf(buf, DATA_FORMAT_IN "%n", val, &read_syms) == 1) {
        size_t i = read_syms;
        while (i < buf_size && buf[i] != '\0') {
            if (!isspace((unsigned char)buf[i++])) {
                return false;
            }
        }
        return true; // константа
    }
    return false;
}

got_node_info_t ParseNodeData(const char *str, size_t i, read_node_info_t which_node) {
    assert(str);

    if (CheckIfVariable(str[i], str + i, MAX_STR_SIZE - i)) {
        return (got_node_info_t){.val = {.var_ind = GetVariableNumBySym(str[i])}, .val_info = which_node, .type = VARIABLE};
    }
    elem_tree_t val = DATA_DEFAULT_VAL;
    if (CheckIfConst(str + i, MAX_STR_SIZE - i, &val)) {
        return (got_node_info_t){.val = {.const_val = val}, .val_info = which_node, .type = CONST};
    }
    funcs_t got_func = GetFuncFromStr(str + i);
    if (got_func != UNKOWN_F) {
        return (got_node_info_t){.val = {.func_type = got_func}, .val_info = which_node, .type = OPERATION};
    }
    return (got_node_info_t){.val = {.const_val = DATA_DEFAULT_VAL}, .val_info = NODE_LOST_VAL, .type = CONST};
}

got_node_info_t GetReadNodeInfo(FILE *fp) {
    assert(fp);

    char str[MAX_STR_SIZE] = {};
    int sym = CopyNodeData(str, fp);
    size_t i = 0;
    while (i < MAX_STR_SIZE && isspace((unsigned char)str[i])) {
        i++;
    }
    if (sym == RIGHT_BRACE_SYM) {
        return ParseNodeData(str, i, NODE_IS_LAST);
    }
    // printf("<%s>\n", str);
    return ParseNodeData(str, i, NODE_HAS_VAL);
}

funcs_t GetFuncFromStr(const char *buf) {
    assert(buf);

    size_t read_size = 0;
    printf("<%s>\n", buf);
    for (size_t i = 0; i < FUNCS_ARR_SIZE; i++) {
        if ((read_size = strlen(FUNCS_LIST[i].form)) > strlen(buf)) {
            continue;
        }
        if (strncmp(buf, FUNCS_LIST[i].form, read_size) == 0) {
            const char *tmp = buf + read_size;
            while (*tmp != '\0') {
                if (!isspace((unsigned char)(*tmp++))) {
                    V_ERRS(fprintf(stderr, "Wrong function syntax\n");)
                    return UNKOWN_F;
                }
            }
            return FUNCS_LIST[i].func_name;
        }
    }
    V_ERRS(fprintf(stderr, "Got unknown function\n");)
    return UNKOWN_F;
}

bool CheckIfVariable(int sym, const char *buf, size_t buf_size) {
    assert(buf);

    if (GetVariableNumBySym(sym) != 0) {
        size_t j = 1;
        while (j < buf_size && buf[j] != '\0') {
            if (!isspace((unsigned char)buf[j++])) {
                return false;
            }
        }
        return true;
    }
    return false;
}

size_t GetVariableNumBySym(int sym) {
    for (size_t i = 0; i < VARS_BY_NUM_ARR_SIZE; i++) {
        if (VARIABLES_BY_NUM[i].symbol == sym) {
            return VARIABLES_BY_NUM[i].arr_ind;
        }
    }
    return 0;
}

tree_node_t *GetNodesFromFile(FILE *fp, tree_node_t *par_node) {
    assert(fp);
    assert(par_node);

    SkipFileSpaces(fp);
    int sym = '\0';
    if ((sym = fgetc(fp)) == EOF) {
        return NULL;
    }
    if (sym != LEFT_BRACE_SYM) {
        ungetc(sym, fp);
        return NULL;
    }
    got_node_info_t info = GetReadNodeInfo(fp);
    if ((info.val_info == NODE_LOST_VAL) || 
        (info.type == OPERATION && info.val_info == NODE_IS_LAST) || // Последняя нода не может быть операцией
        (info.type != OPERATION && info.val_info == NODE_HAS_VAL)) { // Промежуточная нода может быть только операцией
        // printf("1: %d, 2: %d, 3: %d\n", info.val_info == NODE_LOST_VAL, info.type == OPERATION && info.val_info == NODE_IS_LAST, info.type != OPERATION && info.val_info != NODE_HAS_VAL);
        SkipCloseBrace(fp);
        return NULL;
    }
    tree_node_t *cur_node = NewNode(info.type, info.val, par_node, NULL, NULL);
    if (cur_node != NULL) {
        return FillGotNode(fp, &cur_node, &info);
    }
    else {
        SkipCloseBrace(fp);
        return NULL;
    }
}

tree_node_t *FillGotNode(FILE *fp, tree_node_t **cur_node, got_node_info_t *info) {
    assert(fp);
    assert(cur_node);
    assert(*cur_node);
    assert(info);

    if (info->val_info == NODE_IS_LAST) { // Нода последняя
        SkipCloseBrace(fp);
        return *cur_node;
    }
    size_t n_args = GetFuncArgsAmount(info->val.func_type);
    if (n_args == 1) {
        // printf("%s\n", GetFuncNameByNum(info->val.func_type));
        (*cur_node)->left_node = GetNodesFromFile(fp, *cur_node);
        (*cur_node)->right_node = NULL;
        if (SkipCloseBrace(fp) == LEFT_BRACE_SYM || (*cur_node)->left_node == NULL) { // TODO ASK IF RIGHT
            DestroyBranch(cur_node);
            return NULL;
        }
        return *cur_node;
    }
    else if (n_args == 2) {
        (*cur_node)->left_node = GetNodesFromFile(fp, *cur_node);
        (*cur_node)->right_node = GetNodesFromFile(fp, *cur_node);
        SkipCloseBrace(fp);
        if ((*cur_node)->left_node == NULL || (*cur_node)->right_node == NULL) {
            printf("%p has l: %p, r: %p\n", (*cur_node), (*cur_node)->left_node, (*cur_node)->right_node);
            DestroyBranch(cur_node);
            printf("%p", (*cur_node));
            return NULL;
        }
        return *cur_node;
    }
    else {
        DestroyBranch(cur_node);
        return NULL;
    }
}

size_t GetFuncArgsAmount(funcs_t op_f) {
    for (size_t i = 0; i < FUNCS_ARR_SIZE; i++) {
        if (op_f == FUNCS_LIST[i].func_name) {
            return FUNCS_LIST[i].args_amount;
        }
    }
    return 0;
}

void SkipFileSpaces(FILE *fp) {
    assert(fp);

    int sym = '\0';
    while ((sym = fgetc(fp)) != EOF) {
        if (!isspace(sym)) {
            ungetc(sym, fp);
            return ;
        }
    }
}

tree_node_t *GetRootBranchFile(const char *f_name) {
    assert(f_name);

    tree_node_t *root_node = NULL;
    FILE *fp = GetCheckedFile(f_name, "r");
    if (fp == NULL) {
        V_ERRS(fprintf(stderr, "File %s was not opened in \"r\" mode\n", f_name);) \
        return NULL;
    }
    root_node = GetNodesFromFile(fp, ROOT_NODE_NO_ASSERT_PTR);
    fclose(fp);
    if (root_node == NULL) {
        V_ERRS(fprintf(stderr, "Bad root node got from %s file\n", f_name);)
        return NULL; // ...
    }
    root_node->parent = NULL;
    return root_node;
}
#undef ROOT_NODE_NO_ASSERT_PTR

int SkipCloseBrace(FILE *fp) {
    assert(fp);

    SkipFileSpaces(fp);
    int sym = fgetc(fp);
    if (sym != RIGHT_BRACE_SYM && sym != EOF) {
        ungetc(sym, fp);
    }
    return sym;
}

const char *CrPngGraphLine(const char *txt_path, const char *png_path) {
    assert(txt_path);
    assert(png_path);

    size_t full_size = CMD_EXTRA_SYMBOLS_AMOUNT + strlen(txt_path) + strlen(png_path);
    char *cmd_line = (char *)calloc(full_size, sizeof(char));
    if (cmd_line == NULL) {
        return NULL;
    }
    snprintf(cmd_line, full_size, "dot \"%s\" -Tpng  -o \"%s\"", txt_path, png_path);
    return cmd_line;
}

int StartGraphvizTxtCmd(const char *txt_path, const char *png_path) {
    assert(txt_path);
    assert(png_path);

    char *tmp_ptr = (char *)CrPngGraphLine(txt_path, png_path);
    if (tmp_ptr == NULL) {
        V_ERRS(fprintf(stderr, "Did not manage to construct .dot file by %s and %s file-pathes\n", txt_path, png_path);)
        return errno;
    }
    int sys_status = 0;
    system(tmp_ptr);
    sys_status = errno;
    free(tmp_ptr);
    return sys_status;
}

void LaTexDump(FILE *fp, tree_node_t *node) {
    assert(fp);
    assert(node);

    if ((node->left_node != NULL || node->right_node != NULL)) {
        fprintf(fp, "(");
    }
    // fprintf(fp, "(");
    if (node->type == OPERATION && GetFuncArgsAmount(node->data.func_type) == 1) {
        fprintf(fp, " %s ", GetFuncNameByNum(node->data.func_type));
        LaTexDump(fp, node->left_node);
    }
    else {
        if (node->left_node != NULL) {
            LaTexDump(fp, node->left_node);
        }
        switch (node->type) {
        case CONST:
            fprintf(fp, " %lg ", node->data.const_val);
            break;
        case VARIABLE:
            fprintf(fp, " %c ", VARIABLES_BY_NUM[node->data.var_ind].symbol);
            break;
        case OPERATION:
            fprintf(fp, " %s ", GetFuncNameByNum(node->data.func_type));
            break;
        };
        if (node->right_node != NULL) {
            LaTexDump(fp, node->right_node);
        }
    }
    // fprintf(fp, ")");
    if (node->left_node != NULL || node->right_node != NULL) {
        fprintf(fp, ")");
    }
}

// TODO НАЧАТЬ УПРОЩЕНИЕ!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

tree_node_t *CopyBranch(tree_node_t *branch_root) {
    assert(branch_root);

    tree_node_t *node_copy = NewNode(branch_root->type, branch_root->data, NULL, NULL, NULL);
    if (node_copy == NULL) {
        V_ERRS(fprintf(stderr, "Did not manage to copy the node for %p", branch_root);)
        return NULL;
    }
    if (branch_root->left_node != NULL) {
        node_copy->left_node = CopyBranch(branch_root->left_node);
        if (node_copy->left_node == NULL) {
            DestroyBranch(&node_copy);
            return NULL;
        }
        node_copy->left_node->parent = node_copy;
    }
    if (branch_root->right_node != NULL) {
        node_copy->right_node = CopyBranch(branch_root->right_node);
        if (node_copy->right_node == NULL) {
            DestroyBranch(&node_copy);
            return NULL;
        }
        node_copy->right_node->parent = node_copy;
    }
    return node_copy;
}

// #define _ADD(___node_left_, ___node_right_) NewNode(OPERATION, (node_data_t){.func_type = ADD_F}, NULL, ___node_left_, ___node_right_)
// #define _MULT(___node_left_, ___node_right_) NewNode(OPERATION, (node_data_t){.func_type = MULT_F}, NULL, ___node_left_, ___node_right_)
// #define _DIV(___div_ed_, ___div_ing_) NewNode(OPERATION, (node_data_t){.func_type = DIV_F},  NULL, ___div_ed_, ___div_ing_)
// #define _SUB(___sub_ed_, ___sub_ing_) NewNode(OPERATION, (node_data_t){.func_type = SUB_F}, NULL, ___sub_ed_, ___sub_ing_)
#define _NUM(___val_) NewNode(CONST, (node_data_t){.const_val = ___val_}, NULL, NULL, NULL)
#define _VAR(___var_) NewNode(VARIABLE, (node_data_t){.var_ind = ___var_}, NULL, NULL, NULL)

#define _ADD(___node_left_, ___node_right_) NewDoubleArgNode(ADD_F, ___node_left_, ___node_right_)
#define _MULT(___node_left_, ___node_right_) NewDoubleArgNode(MULT_F, ___node_left_, ___node_right_)
#define _SUB(___node_left_, ___node_right_) NewDoubleArgNode(SUB_F, ___node_left_, ___node_right_)
#define _DIV(___node_left_, ___node_right_) NewDoubleArgNode(DIV_F, ___node_left_, ___node_right_)
#define _POW(___node_left_, ___node_right_) NewDoubleArgNode(POW_F, ___node_left_, ___node_right_)
#define _LN(___arg_node_)  NewSingleArgNode(LN_F, ___arg_node_)
#define _EXP(___arg_node_) NewSingleArgNode(EXP_F, ___arg_node_)
#define _SIN(___arg_node_) NewSingleArgNode(SIN_F, ___arg_node_)
#define _COS(___arg_node_) NewSingleArgNode(COS_F, ___arg_node_)

#define _DLEFT Diff(node->left_node)
#define _DRIGHT Diff(node->right_node)
#define _CLEFT CopyBranch(node->left_node)
#define _CRIGHT CopyBranch(node->right_node)

tree_node_t *NewSingleArgNode(funcs_t op, tree_node_t *node_left) {
    if (node_left == NULL) {
        return NULL;
    }
    tree_node_t *res = NewNode(OPERATION, (node_data_t){.func_type = op}, NULL, node_left, NULL);
    if (res == NULL) {
        DestroyBranch(&node_left);
    }
    return res;
}

tree_node_t *NewDoubleArgNode(funcs_t op, tree_node_t *node_left, tree_node_t *node_right) {
    if (node_left == NULL || node_right == NULL) {
        if (node_left != NULL) {
            DestroyBranch(&node_left);
        }
        if (node_right != NULL) {
            DestroyBranch(&node_right);
        }
        return NULL;
    }
    tree_node_t *res = NewNode(OPERATION, (node_data_t){.func_type = op}, NULL, node_left, node_right);
    if (res == NULL) {
        if (node_left != NULL) {
            DestroyBranch(&node_left);
        }
        if (node_right != NULL) {
            DestroyBranch(&node_right);
        }
    }
    return res;
}

tree_node_t *Diff(tree_node_t *node) {
    assert(node);

    switch (node->type) {
    case CONST:
        return _NUM(0);
    case VARIABLE:
        return _NUM(1);
    case OPERATION:
        switch (node->data.func_type) {
        case ADD_F:
            return _ADD(_DLEFT, _DRIGHT);
        case MULT_F:
            return _ADD(_MULT(_DLEFT, _CRIGHT), _MULT(_CLEFT, _DRIGHT));
        case SUB_F:
            return _SUB(_DLEFT, _DRIGHT);
        case DIV_F:
            return _DIV(_SUB(_MULT(_DLEFT, _CRIGHT), _MULT(_CLEFT, _DRIGHT)), _MULT(_CRIGHT, _CRIGHT));
        case POW_F:
            return PowerDiff(node);
        case LN_F:
            return _DIV(_DLEFT, _CLEFT);
        case EXP_F:
            return _MULT(CopyBranch(node), _DLEFT);
        case SIN_F:
            return _MULT(_COS(_CLEFT), _DLEFT);
        case COS_F:
            return _MULT(_MULT(_NUM(-1), _SIN(_CLEFT)), _DLEFT);
        case UNKOWN_F:
            return NULL;
        };
    };
    return NULL;
}

tree_node_t *PowerDiff(tree_node_t *node) {
    assert(node);

    bool in_left = false, in_right = false;
    if (node->left_node != NULL) {
        in_left = FindVarBranch(node->left_node);
    }
    if (node->right_node != NULL) {
        in_right = FindVarBranch(node->right_node);
    }
    if (in_left == 0) {
        if (in_right == 0) {
            return _NUM(0);
        }
        return _MULT(_MULT(_LN(_CLEFT), CopyBranch(node)), _DRIGHT);
    }
    else {
        if (in_right == 0) {
            return _MULT(_MULT(_NUM(CalcBranch(node->right_node)), 
                _POW(_CLEFT, _SUB(_NUM(CalcBranch(node->right_node)), _NUM(1)))), _DLEFT);
        }
        return _MULT(CopyBranch(node), _ADD(_MULT(_DRIGHT, _LN(_CLEFT)), 
            _DIV(_MULT(_CRIGHT, _DLEFT), _CLEFT)));
    }
}

elem_tree_t CalcBranch(tree_node_t *node) { // NEED MACROS?
    assert(node);

    switch (node->type) {
    case CONST:
        return node->data.const_val;
    case VARIABLE:
        return VARIABLES_BY_NUM[node->data.var_ind].value;
    case OPERATION:
        elem_tree_t res = 0;
        switch (node->data.func_type) {
        case ADD_F:
            if (node->left_node != NULL) {
                res = CalcBranch(node->left_node);
            }
            if (node->right_node != NULL) {
                res += CalcBranch(node->right_node);
            }
            return res;
        case MULT_F:
            if (node->left_node != NULL) {
                res = CalcBranch(node->left_node);
            }
            if (node->right_node != NULL) {
                res *= CalcBranch(node->right_node);
            }
            return res;
        case SUB_F:
            if (node->left_node != NULL) {
                res = CalcBranch(node->left_node);
            }
            if (node->right_node != NULL) {
                res -= CalcBranch(node->right_node);
            }
            return res;
        case DIV_F:
            if (node->left_node != NULL) {
                res = CalcBranch(node->left_node);
            }
            if (node->right_node != NULL) {
                elem_tree_t diver = CalcBranch(node->right_node);
                if (fabs(diver) > DBL_EPS) {
                    res /= CalcBranch(node->right_node);
                }
                else {
                    res = __DBL_MAX__;
                }
            }
            return res;
        case POW_F:
            if (node->left_node != NULL ) {
                res = CalcBranch(node->left_node);
            }
            if (node->right_node != NULL) {
                res = pow(res, CalcBranch(node->right_node));
            }
            return res;
        case LN_F:
            return log(CalcBranch(node->left_node));
        case EXP_F:
            return exp(CalcBranch(node->left_node));
        case SIN_F:
            return sin(CalcBranch(node->left_node));
        case COS_F:
            return cos(CalcBranch(node->left_node));
        case UNKOWN_F:
            return DATA_DEFAULT_VAL;
        };
    };
    return DATA_DEFAULT_VAL;
}

bool FindVarBranch(tree_node_t *cur_node) {
    assert(cur_node);

    if (cur_node->type == VARIABLE) {
        return true;
    }
    bool found = false;
    if (cur_node->left_node != NULL) {
        found |= FindVarBranch(cur_node->left_node);
    }
    if (cur_node->right_node != NULL) {
        found |= FindVarBranch(cur_node->right_node);
    }
    return found;
}

#endif // GYMINATOR_H