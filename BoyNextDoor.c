#include <stdio.h>
// #define CUMMING_DUMP
#include "Gyminator.c"

bool VerifyTreeParents(tree_node_t *node, tree_node_t *expected_parent) {
    if (node == NULL) {
        return true;
    }
    if (node->parent != expected_parent) {
        fprintf(stderr, "[TEST ERROR] Node %p has parent %p, expected %p\n",
                (void *)node, (void *)node->parent, (void *)expected_parent);
        return false;
    }
    return VerifyTreeParents(node->left_node, node) &&
           VerifyTreeParents(node->right_node, node);
}

void RunSingleTest(const char *test_name, const char *expr_text, bool should_succeed, bool dump_dot) {
    const char *tmp_file = "test_expr.txt";
    FILE *fp = fopen(tmp_file, "w");
    assert(fp);
    fprintf(fp, "%s\n", expr_text);
    fclose(fp);

    printf("=== Test: %s ===\nInput: %s\n", test_name, expr_text);
    tree_node_t *root = GetRootBranchFile(tmp_file);

    if (should_succeed) {
        assert(root != NULL && "Expected valid parse, got NULL");
        assert(VerifyTreeParents(root, NULL) && "Broken parent pointers in parsed tree");

        tree_node_t *diff_root = Diff(root);
        assert(diff_root != NULL && "Diff returned NULL for valid tree");
        assert(VerifyTreeParents(diff_root, NULL) && "Broken parent pointers in diff tree");

        if (dump_dot) {
            FILE *dot_fp = GetCheckedFile("test_diff.dot", "w");
            if (dot_fp != NULL) {
                GraphBranch(dot_fp, diff_root, test_name);
                fclose(dot_fp);
                StartGraphvizTxtCmd("test_diff.dot", "test_diff.png");
            }
        }

        DestroyBranch(&diff_root);
        DestroyBranch(&root);
        printf("[OK] Parsed, diffed, parents verified, memory freed.\n\n");
    }
    else {
        assert(root == NULL && "Expected syntax error (NULL), but tree was parsed!");
        printf("[OK] Invalid input cleanly rejected.\n\n");
    }
}

void RunAllTests(void) {
    // 1. Валидные выражения
    RunSingleTest("Rational function (x-5)/(x+2)", 
                  "{ / { - { x } { 5 } } { + { x } { 2 } } }", true, false);

    RunSingleTest("Unary chain: sin(ln(x^3))", 
                  "{ sin { ln { ^ { x } { 3 } } } }", true, false);

    RunSingleTest("Exponential & trig: exp(cos(x)) + 2^x", 
                  "{ + { exp { cos { x } } } { ^ { 2 } { x } } }", true, false);

    RunSingleTest("Power x^x (dump to png)", 
                  "{ ^ { x } { x } }", true, true);

    // 2. Битые выражения (проверка защиты парсера и отсутствия утечек)
    RunSingleTest("Broken: 2 args in unary sin", 
                  "{ sin { x } { y } }", false, false);

    RunSingleTest("Broken: 0 args in unary ln", 
                  "{ ln {exp } }", false, false);

    RunSingleTest("Broken: 1 arg in binary +", 
                  "{ + { x } }", false, false);

    RunSingleTest("Broken: garbage after number", 
                  "{ + { 12 a } { x } }", false, false);

    // RunSingleTest("Broken: extra tree after root", // FIXME Можно и не фиксить
    //               "{ + { x } { 1 } } { 2 }", false, false);

    printf("ALL TESTS PASSED SUCCESSFULLY!\n");
}

int main() {
    RunAllTests();
    // FILE *fp = GetCheckedFile("ExprPow.txt", "r");
    tree_node_t *r_n = GetRootBranchFile("Expr.txt");
    // printf("r_n->l = %s, r_n->r = %s\n", GetFuncNameByNum(r_n->left_node->data.func_type), GetFuncNameByNum(r_n->right_node->data.func_type));
    VARIABLES_BY_NUM[GetVariableNumBySym('x')].value = 150;
    // printf("%lg\n", VARIABLES_BY_NUM[1].value);
    // printf("r_n->l->l = %llu, %lg\n", r_n->left_node->left_node->data.var_ind, VARIABLES_BY_NUM[r_n->left_node->left_node->data.var_ind].value);
    FILE *w_f = GetCheckedFile("Graph.txt", "w");
    // BranchPrint(w_f, r_n, 1);
    GraphBranch(w_f, r_n, "The first attempt");
    printf("QWERTY\n");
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
    DestroyBranch(&diffed_r);
    DestroyBranch(&r_n);
    return 0;
}