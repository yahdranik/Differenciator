#include "../HEADERS/Diff.h"
#include "../HEADERS/dif_DSL.h"
#include "../../BIN_TREE/HEADERS/Tree_Fill_Ops.h"
#include "../HEADERS/Latex.h"
#include "../../BIN_TREE/HEADERS/Tree_Print_Ops.h"

dif_error_t (*dif_comands[])(tree_t*, node_t*, node_t**, const char*, FILE*) = {
    dif_add, dif_sub, dif_div, dif_mul, dif_deg,
    dif_log, dif_ln, dif_sin, dif_cos, dif_tg, dif_ctg,
    dif_arcsin, dif_arccos, dif_arctg, dif_arcctg,
    dif_exp, dif_sh, dif_ch, dif_th
};
                              
dif_error_t copy_node(tree_t* tree, node_t* node, node_t** new_node)
{
    if (tree == NULL || new_node == NULL)
    {
        return DIF_ERROR;
    }
    
    if (node == NULL)
    {
        return DIF_SUCCESS;
    }

    tree_error_t res_create = TREE_ERROR;

    switch (node->type)
    {
        case NODE_NUM:
            res_create = node_create_num(tree, new_node, node->value.num);
            break;

        case NODE_VAR:
            res_create = node_create_var(tree, new_node, node->value.str);
            break;

        case NODE_OPER:
            res_create = node_create_oper(tree, new_node, node->value.oper);
            break;

        default:
            return DIF_ERROR;
    }

    if (res_create == TREE_ERROR)
    {
        #ifdef DEBUG
        tree->error |= TREE_NODE_CREATE_FAIL;
        #endif

        return DIF_ERROR;
    }

    dif_error_t res_copy_left = copy_node(tree, node->left, &(*new_node)->left);

    if (res_copy_left == DIF_ERROR)
    {
        node_destroy(tree, new_node);
        return DIF_ERROR;
    }

    dif_error_t res_copy_right = copy_node(tree, node->right, &(*new_node)->right);

    if (res_copy_right == DIF_ERROR)
    {
        node_destroy(tree, new_node);
        return DIF_ERROR;
    }

    return DIF_SUCCESS;
}


dif_error_t dif_tree(tree_t* tree, tree_t** new_tree, const char* variable, FILE* tex)
{
    if (tree == NULL || new_tree == NULL || tree->root == NULL ||
        variable == NULL || *variable == '\0')
    {
        return DIF_ERROR;
    }

    *new_tree = (tree_t*) calloc(1, sizeof(tree_t));

    if (*new_tree == NULL)
        return DIF_ERROR;

    if (tree_init(*new_tree) == TREE_ERROR)
    {
        free(*new_tree);
        *new_tree = NULL;
        return DIF_ERROR;
    }

    if (dif_nodes(tree, tree->root, &(*new_tree)->root,
                  variable, tex) == DIF_ERROR)
    {
        tree_destroy(*new_tree);
        free(*new_tree);
        *new_tree = NULL;
        return DIF_ERROR;
    }

    tree_set_parents(*new_tree);
    return DIF_SUCCESS;
}


dif_error_t dif_nodes(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL || variable == NULL)
    {
        return DIF_ERROR;
    }

    switch (node->type)
    {
        case NODE_NUM:
            if (node_create_num(tree, diffed_node, 0) == TREE_ERROR)
            {
                tree->error |= DIF_NODE_NOT_CREATE;
                return DIF_ERROR;
            }
            break;

        case NODE_VAR:
        {
            double der = (strcmp(node->value.str, variable) == 0) ? 1 : 0;

            if (node_create_num(tree, diffed_node, der) == TREE_ERROR)
            {
                tree->error |= DIF_NODE_NOT_CREATE;
                return DIF_ERROR;
            }
            break;
        }

        case NODE_OPER:
            if (dif_oper(tree, node, diffed_node, variable, tex) == DIF_ERROR)
                return DIF_ERROR;

            if (tex != NULL)
            {
                print_latex_diff_step(tree, node, *diffed_node, variable, tex);
            }
            break;

        default:
            tree->error |= TREE_INCORRECT_NODE_TYPE;
            return DIF_ERROR;
    }

    return DIF_SUCCESS;
}


dif_error_t dif_oper(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL || variable == NULL)
    {
        return DIF_ERROR;
    }

    node_ops oper = node->value.oper;

    if (oper >= 0 && oper < COUNT_DIF_COMANDS)
    {
        if (dif_comands[oper](tree, node, diffed_node, variable, tex) == DIF_ERROR)
        {
            return DIF_ERROR;
        }
    }
    else
    {
        tree->error |= TREE_INCORRECT_OPER;
        return DIF_ERROR;
    }

    return DIF_SUCCESS;
}

dif_error_t dif_add(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    _OP(NODE_ADD);
    _DL(&L(OUT));
    _DR(&R(OUT));

    // tree_t new_tree = {};
    // new_tree.root = *diffed_node;
    // print_latex(tree,  &new_tree);

    return DIF_SUCCESS;
}

dif_error_t dif_sub(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL)
        return DIF_ERROR;

    *diffed_node = NULL;

    _OP(NODE_SUB);
    _DL(&L(OUT));
    _DR(&R(OUT));

    // tree_t new_tree = {};
    // new_tree.root = *diffed_node;
    // print_latex(tree,  &new_tree);

    return DIF_SUCCESS;
}

dif_error_t dif_mul(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    _OP(NODE_ADD);

    _SUB_OP(NODE_MUL, &L(OUT));
    _DL(&L(L(OUT)));
    _CR(&R(L(OUT)));

    _SUB_OP(NODE_MUL, &R(OUT));
    _CL(&L(R(OUT)));
    _DR(&R(R(OUT)));

    return DIF_SUCCESS;
}

dif_error_t dif_div(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    _OP(NODE_DIV);
    _SUB_OP(NODE_SUB, &L(OUT));

    _SUB_OP(NODE_MUL, &L(L(OUT)));
    _DL(&L(L(L(OUT))));
    _CR(&R(L(L(OUT))));

    _SUB_OP(NODE_MUL, &R(L(OUT)));
    _CL(&L(R(L(OUT))));
    _DR(&R(R(L(OUT))));

    _SUB_OP(NODE_DEG, &R(OUT));
    _CR(&L(R(OUT)));
    _SUB_CONST(2, &R(R(OUT)));

    return DIF_SUCCESS;
    
}

dif_error_t dif_deg(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    if (node->right == NULL || node->left == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_INCORRECT_OPER;
        #endif

        return DIF_ERROR;
    }

    if (node->right->type == NODE_NUM)
    {
        return dif_deg_num(tree, node, diffed_node, variable, tex);
    }

    return dif_deg_oper(tree, node, diffed_node, variable, tex);
}

dif_error_t dif_deg_num(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    double degree = node->right->value.num;

    *diffed_node = NULL;

    if (degree == 0)
    {
        _CONST(0);
        return DIF_SUCCESS;
    }

    if (degree == 1)
    {
        _DL(diffed_node);
        return DIF_SUCCESS;
    }

    _OP(NODE_MUL);

    _SUB_OP(NODE_MUL, &L(OUT));
    _SUB_CONST(degree, &L(L(OUT)));

    _SUB_OP(NODE_DEG, &R(L(OUT)));
    _CL(&L(R(L(OUT))));
    _SUB_CONST(degree - 1, &R(R(L(OUT))));

    _DL(&R(OUT));

    return DIF_SUCCESS;
}

dif_error_t dif_deg_oper(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    *diffed_node = NULL;

    _OP(NODE_MUL);
    _CN(&L(OUT));                               

    _SUB_OP(NODE_ADD, &R(OUT));

    _SUB_OP(NODE_MUL, &L(R(OUT)));
    _DR(&L(L(R(OUT))));                            
    _SUB_OP(NODE_LN, &R(L(R(OUT))));
    _CL(&L(R(L(R(OUT)))));                    

    _SUB_OP(NODE_DIV, &R(R(OUT)));
    _SUB_OP(NODE_MUL, &L(R(R(OUT))));
    _CR(&L(L(R(R(OUT)))));                         
    _DL(&R(L(R(R(OUT)))));                         
    _CL(&R(R(R(OUT))));                            

    return DIF_SUCCESS;
}

dif_error_t dif_log(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    *diffed_node = NULL;
    _OP(NODE_DIV);
    _DR(&L(OUT));
    _SUB_OP(NODE_MUL, &R(OUT));
    _CR(&L(R(OUT)));
    _SUB_OP(NODE_LN, &R(R(OUT)));
    _CL(&L(R(R(OUT))));

    return DIF_SUCCESS;
}

dif_error_t dif_ln(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    *diffed_node = NULL;
    _OP(NODE_DIV);
    _DL(&L(OUT));
    _CL(&R(OUT));

    return DIF_SUCCESS;
}

dif_error_t dif_sin(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    *diffed_node = NULL;
    _OP(NODE_MUL);
    _SUB_OP(NODE_COS, &L(OUT));
    _CL(&L(L(OUT)));
    _DL(&R(OUT));

    return DIF_SUCCESS;
}

dif_error_t dif_cos(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    *diffed_node = NULL;
    _OP(NODE_MUL);
    _SUB_OP(NODE_MUL, &L(OUT));
    _SUB_CONST(-1, &L(L(OUT)));
    _SUB_OP(NODE_SIN, &R(L(OUT)));
    _CL(&L(R(L(OUT))));
    _DL(&R(OUT));

    return DIF_SUCCESS;
}

dif_error_t dif_tg(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    *diffed_node = NULL;
    _OP(NODE_DIV);
    _DL(&L(OUT));
    _SUB_OP(NODE_DEG, &R(OUT));
    _SUB_OP(NODE_COS, &L(R(OUT)));
    _CL(&L(L(R(OUT))));
    _SUB_CONST(2, &R(R(OUT)));

    return DIF_SUCCESS;
}

dif_error_t dif_ctg(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    *diffed_node = NULL;
    _OP(NODE_DIV);
    _SUB_OP(NODE_MUL, &L(OUT));
    _SUB_CONST(-1, &L(L(OUT)));
    _DL(&R(L(OUT)));
    _SUB_OP(NODE_DEG, &R(OUT));
    _SUB_OP(NODE_SIN, &L(R(OUT)));
    _CL(&L(L(R(OUT))));
    _SUB_CONST(2, &R(R(OUT)));

    return DIF_SUCCESS;
}

dif_error_t dif_arcsin(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    *diffed_node = NULL;
    _OP(NODE_DIV);
    _DL(&L(OUT));
    _SUB_OP(NODE_DEG, &R(OUT));
    _SUB_OP(NODE_SUB, &L(R(OUT)));
    _SUB_CONST(1, &L(L(R(OUT))));
    _SUB_OP(NODE_DEG, &R(L(R(OUT))));
    _CL(&L(R(L(R(OUT)))));
    _SUB_CONST(2, &R(R(L(R(OUT)))));
    _SUB_CONST(0.5, &R(R(OUT)));

    return DIF_SUCCESS;
}

dif_error_t dif_arccos(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    *diffed_node = NULL;
    _OP(NODE_DIV);
    _SUB_OP(NODE_MUL, &L(OUT));
    _SUB_CONST(-1, &L(L(OUT)));
    _DL(&R(L(OUT)));
    _SUB_OP(NODE_DEG, &R(OUT));
    _SUB_OP(NODE_SUB, &L(R(OUT)));
    _SUB_CONST(1, &L(L(R(OUT))));
    _SUB_OP(NODE_DEG, &R(L(R(OUT))));
    _CL(&L(R(L(R(OUT)))));
    _SUB_CONST(2, &R(R(L(R(OUT)))));
    _SUB_CONST(0.5, &R(R(OUT)));

    return DIF_SUCCESS;
}

dif_error_t dif_arctg(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    *diffed_node = NULL;
    _OP(NODE_DIV);
    _DL(&L(OUT));
    _SUB_OP(NODE_ADD, &R(OUT));
    _SUB_CONST(1, &L(R(OUT)));
    _SUB_OP(NODE_DEG, &R(R(OUT)));
    _CL(&L(R(R(OUT))));
    _SUB_CONST(2, &R(R(R(OUT))));

    return DIF_SUCCESS;
}

dif_error_t dif_arcctg(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    *diffed_node = NULL;
    _OP(NODE_DIV);
    _SUB_OP(NODE_MUL, &L(OUT));
    _SUB_CONST(-1, &L(L(OUT)));
    _DL(&R(L(OUT)));
    _SUB_OP(NODE_ADD, &R(OUT));
    _SUB_CONST(1, &L(R(OUT)));
    _SUB_OP(NODE_DEG, &R(R(OUT)));
    _CL(&L(R(R(OUT))));
    _SUB_CONST(2, &R(R(R(OUT))));

    return DIF_SUCCESS;
}

dif_error_t dif_exp(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    *diffed_node = NULL;
    _OP(NODE_MUL);
    _SUB_OP(NODE_EXP, &L(OUT));
    _CL(&L(L(OUT)));
    _DL(&R(OUT));

    return DIF_SUCCESS;
}

dif_error_t dif_sh(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    *diffed_node = NULL;
    _OP(NODE_MUL);
    _SUB_OP(NODE_CH, &L(OUT));
    _CL(&L(L(OUT)));
    _DL(&R(OUT));

    return DIF_SUCCESS;
}

dif_error_t dif_ch(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    *diffed_node = NULL;
    _OP(NODE_MUL);
    _SUB_OP(NODE_SH, &L(OUT));
    _CL(&L(L(OUT)));
    _DL(&R(OUT));

    return DIF_SUCCESS;
}

dif_error_t dif_th(tree_t* tree, node_t* node, node_t** diffed_node, const char* variable, FILE* tex)
{
    if (tree == NULL || node == NULL || diffed_node == NULL) return DIF_ERROR;

    *diffed_node = NULL;
    _OP(NODE_DIV);
    _DL(&L(OUT));
    _SUB_OP(NODE_DEG, &R(OUT));
    _SUB_OP(NODE_CH, &L(R(OUT)));
    _CL(&L(L(R(OUT))));
    _SUB_CONST(2, &R(R(OUT)));

    return DIF_SUCCESS;
}