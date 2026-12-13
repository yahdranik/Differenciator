#include "../HEADERS/Simplify.h"
#include "../../BIN_TREE/HEADERS/Tree_Fill_Ops.h"
#include "../HEADERS/dif_DSL.h"

dif_error_t simplify_tree(tree_t* tree, tree_t* simp_tree)
{
    if (tree == NULL || simp_tree == NULL)
    {
        return DIF_ERROR;
    }

    if (simplify_nodes(simp_tree, &simp_tree->root) == DIF_ERROR)
    {
        simp_tree->error |= DIF_SIMPLIFY_FAIL;
        return DIF_ERROR;
    }

    tree_set_parents(simp_tree);

    return DIF_SUCCESS;
}

dif_error_t simplify_nodes(tree_t* tree, node_t** node)
{
    if (tree == NULL) return DIF_ERROR;
    if (*node == NULL) return DIF_SUCCESS;

    if ((*node)->type != NODE_OPER)
    {
        return DIF_SUCCESS;
    }

    if (simplify_nodes(tree, &(*node)->left) == DIF_ERROR)
    {
        return DIF_ERROR;
    }

    if (simplify_nodes(tree, &(*node)->right) == DIF_ERROR)
    {
        return DIF_ERROR;
    }

    return get_simplify_node(tree, node);
}

dif_error_t get_simplify_node(tree_t* tree, node_t** node)
{
    if ((*node)->value.oper >= COUNT_DIF_COMANDS)
    {
        return DIF_SUCCESS;
    }

    if (L(*node) == NULL || R(*node) == NULL)
    {
        return DIF_SUCCESS;
    }

    if (L(*node)->type == NODE_NUM && R(*node)->type == NODE_NUM)
    {
        return simplify_consts(tree, node);
    }

    return simplify_neutral(tree, node);
}

dif_error_t simplify_consts(tree_t* tree, node_t** node)
{
    double left_value = L(*node)->value.num;
    double right_value = R(*node)->value.num;
    double result = 0;

    switch ((*node)->value.oper)
    {
        case NODE_ADD:
            result = left_value + right_value;
            break;

        case NODE_SUB:
            result = left_value - right_value;
            break;

        case NODE_MUL:
            result = left_value * right_value;
            break;

        case NODE_DIV:
            if (right_value == 0) return DIF_SUCCESS;
            result = left_value / right_value;
            break;

        case NODE_DEG:
            result = pow(left_value, right_value);
            break;

        case NODE_LOG:
        case NODE_LN:
        case NODE_SIN:
        case NODE_COS:
        case NODE_TG:
        case NODE_CTG:
        case NODE_ARCSIN:
        case NODE_ARCCOS:
        case NODE_ARCTG:
        case NODE_ARCCTG:
        case NODE_EXP:
        case NODE_SH:
        case NODE_CH:
        case NODE_TH:
        default:
            return DIF_SUCCESS;
    }

    return node_to_num(tree, node, result);
}

dif_error_t simplify_neutral(tree_t* tree, node_t** node)
{
    node_t* left = L(*node);
    node_t* right = R(*node);

    switch ((*node)->value.oper)
    {
        case NODE_ADD:
            if (is_num_value(left, 0))
            {
                return node_to_child(tree, node, &R(*node));
            }
            if (is_num_value(right, 0))
            {
                return node_to_child(tree, node, &L(*node));
            }
            break;
        
        case NODE_SUB:
            if (is_num_value(right, 0))
            {
                return node_to_child(tree, node, &L(*node));
            }
            break;

        case NODE_MUL:
            if (is_num_value(left, 0) || is_num_value(right, 0))
            {
                return node_to_num(tree, node, 0);
            }
            else if (is_num_value(left, 1))
            {
                return node_to_child(tree, node, &R(*node));
            }
            else if (is_num_value(right, 1))
            {
                return node_to_child(tree, node, &L(*node));
            }
            break;

        case NODE_DIV:
            if (is_num_value(left, 0) && !is_num_value(right, 0))
            {
                return node_to_num(tree, node, 0);
            }
            if (is_num_value(right, 1))
            {
                return node_to_child(tree, node, &L(*node));
            }
            break;

        case NODE_DEG:
            if (is_num_value(right, 0) || is_num_value(left, 1))
            {
                return node_to_num(tree, node, 1);
            }
            else if (is_num_value(right, 1))
            {
                return node_to_child(tree, node, &L(*node));
            }
            break;
        
        case NODE_LOG:
        case NODE_LN:
        case NODE_SIN:
        case NODE_COS:
        case NODE_TG:
        case NODE_CTG:
        case NODE_ARCSIN:
        case NODE_ARCCOS:
        case NODE_ARCTG:
        case NODE_ARCCTG:
        case NODE_EXP:
        case NODE_SH:
        case NODE_CH:
        case NODE_TH:
        default:
            break;
    }

    return DIF_SUCCESS;
}

dif_error_t node_to_child(tree_t* tree, node_t** node, node_t** child)
{
    node_t* temp = *child;
    *child =  NULL;
    if (node_destroy(tree, node) == TREE_ERROR)
    {
        return DIF_ERROR;
    }

    *node = temp;

    return DIF_SUCCESS;
}

bool is_num_value(node_t* node, double value)
{
    if (node->type != NODE_NUM) return false;
    return fabs(node->value.num - value) < 1e-9;
}

dif_error_t node_to_num(tree_t* tree, node_t** node, double value)
{
    node_t* new_node = NULL;

    if (node_create_num(tree, &new_node, value) == TREE_ERROR)
    {
        tree->error |= DIF_NODE_NOT_CREATE;
        return DIF_ERROR;
    }

    node_destroy(tree, node);
    *node = new_node;

    return DIF_SUCCESS;
}
