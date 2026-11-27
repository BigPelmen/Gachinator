#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <ctype.h>
#include <stdarg.h>
#define CUMMING_DUMP
#include "Gyminator.c"

int main() {
    // FILE *fp = GetCheckedFile("ExprPow.txt", "r");
    tree_node_t *r_n = GetRootBranchFile("ExprPow.txt");
    // printf("r_n->l = %s, r_n->r = %s\n", GetFuncNameByNum(r_n->left_node->data.func_type), GetFuncNameByNum(r_n->right_node->data.func_type));
    VARIABLES_BY_NUM[GetVariableNumBySym('x')].value = 150;
    // printf("%lg\n", VARIABLES_BY_NUM[1].value);
    // printf("r_n->l->l = %llu, %lg\n", r_n->left_node->left_node->data.var_ind, VARIABLES_BY_NUM[r_n->left_node->left_node->data.var_ind].value);
    FILE *w_f = GetCheckedFile("Graph.txt", "w");
    // BranchPrint(w_f, r_n, 1);
    GraphBranch(w_f, r_n, "The first attempt");
    fclose(w_f);
    FILE *latex_f = GetCheckedFile("LaTeX.txt", "w");
    LaTexDump(latex_f, r_n);
    StartGraphvizTxtCmd("Graph.txt", "Pngeshechka.png");
    tree_node_t *diffed_r = Diff(r_n);
    LaTexDump(latex_f, diffed_r);
    w_f = GetCheckedFile("DiffedGraph.txt", "w");
    GraphBranch(w_f, diffed_r, "The diffed attempt");
    fclose(w_f);
    StartGraphvizTxtCmd("DiffedGraph.txt", "DiffedPngeshechka.png");
    fclose(latex_f);
    return 0;
}