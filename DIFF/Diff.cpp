#include "Diff.h"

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

dif_error_t dif_tree(tree_t* tree, tree_t** new_tree)
{
    if (tree == NULL || new_tree == NULL || tree->root == NULL)
    {
        return DIF_ERROR;
    }

    *new_tree = (tree_t*) calloc(1, sizeof(tree_t));
    if (*new_tree == NULL)
    {
        return DIF_ERROR;
    }

    tree_error_t res_init = tree_init(*new_tree);

    if (res_init == TREE_ERROR)
    {
        return DIF_ERROR;
    }

    dif_error_t res_dif = dif_nodes(tree, tree->root, &(*new_tree)->root);

    if (res_dif == DIF_ERROR)
    {
        tree_destroy(*new_tree);
        return DIF_ERROR;
    }

    return DIF_SUCCESS;
}

dif_error_t dif_nodes(tree_t* tree, node_t* node, node_t** diffed_node)
{
    if (tree == NULL) return DIF_ERROR;
    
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
            if (node_create_num(tree, diffed_node, 1) == TREE_ERROR)
            {
                tree->error |= DIF_NODE_NOT_CREATE;
                return DIF_ERROR;
            }
            break;
            
        case NODE_OPER:
            if (dif_oper(tree, diffed_node, node->value.oper) == DIF_ERROR)
            {
                return DIF_ERROR;
            }
            break;
        
        default:
            tree->error |= TREE_INCORRECT_NODE_TYPE;
    }
}

dif_error_t dif_oper(tree_t* tree, node_t* node, node_t** diffed_node)
{
    switch(node->value.oper)
    {
        case NODE_ADD:
            return dif_add(tree, node, diffed_node);
            break;
        
        case NODE_DIV:
            return dif_div(tree, node, diffed_node);
            break;
        
        case NODE_SUB:
            return dif_sub(tree, node, diffed_node);
            break;
        
        case NODE_MUL:
            return dif_mul(tree, node, diffed_node);
            break;

        case NODE_DEG:
            return dif_deg(tree, node, diffed_node);
            break;

        default:
            tree->error |= DIF_INCORRECT_OPER;
            return DIF_ERROR;
            break;
    }
}

dif_error_t dif_add(tree_t* tree, node_t* node, node_t** diffed_node)
{
    if (tree == NULL || node == NULL || diffed_node == NULL)
        return DIF_ERROR;

    node_t* difed_left = NULL;
    node_t* difed_right = NULL;

    if (dif_nodes(tree, node->left, &difed_left) == DIF_ERROR)
        return DIF_ERROR;

    if (dif_nodes(tree, node->right, &difed_right) == DIF_ERROR)
    {
        node_destroy(tree, &difed_left);
        return DIF_ERROR;
    }

    return oper_node_join_left_right(tree, NODE_ADD, difed_left, difed_right, diffed_node);
}

dif_error_t dif_sub(tree_t* tree, node_t* node, node_t** diffed_node)
{
    if (tree == NULL || node == NULL || diffed_node == NULL)
        return DIF_ERROR;

    node_t* difed_left = NULL;
    node_t* difed_right = NULL;

    if (dif_nodes(tree, node->left, &difed_left) == DIF_ERROR)
        return DIF_ERROR;

    if (dif_nodes(tree, node->right, &difed_right) == DIF_ERROR)
    {
        node_destroy(tree, &difed_left);
        return DIF_ERROR;
    }

    return oper_node_join_left_right(tree, NODE_SUB, difed_left, difed_right, diffed_node);
}

dif_error_t oper_node_join_left_right(tree_t* tree, node_ops oper, node_t* left, node_t* right, node_t** new_node)
{
    if (tree == NULL || new_node == NULL)
    {
        return DIF_ERROR;
    }

    if (node_create_oper(tree, new_node, oper) == TREE_ERROR)
    {
        node_destroy(tree, &left);
        node_destroy(tree, &right);
        return DIF_ERROR;
    }

    (*new_node)->left = left;
    (*new_node)->right = right;

    return DIF_SUCCESS;
}

dif_error_t dif_mul(tree_t* tree, node_t* node, node_t** diffed_node)
{
    if (tree == NULL || node == NULL || diffed_node == NULL)
        return DIF_ERROR;

    node_t* difed_left = NULL;
    node_t* difed_right = NULL;
    node_t* copy_left = NULL;
    node_t* copy_right = NULL;
    node_t* first = NULL;
    node_t* second = NULL;

    if (dif_nodes(tree, node->left, &difed_left) == DIF_ERROR ||
        copy_node(tree, node->right, &copy_right) == DIF_ERROR ||
        copy_node(tree, node->left, &copy_left) == DIF_ERROR ||
        dif_nodes(tree, node->right, &difed_right) == DIF_ERROR)
    {
        goto error;
    }

    if (oper_node_join_left_right(tree, NODE_MUL, difed_left, copy_right, &first) == DIF_ERROR)
    {
        difed_left = NULL;
        copy_right = NULL;
        goto error;
    }

    difed_left = NULL;
    copy_right = NULL;

    if (oper_node_join_left_right(tree, NODE_MUL, copy_left, difed_right, &second) == DIF_ERROR)
    {
        copy_left = NULL;
        difed_right = NULL;
        goto error;
    }

    copy_left = NULL;
    difed_right = NULL;

    if (oper_node_join_left_right(tree, NODE_ADD, first, second, diffed_node) == DIF_ERROR)
    {
        first = NULL;
        second = NULL;
        goto error;
    }

    return DIF_SUCCESS;

    error:
    node_destroy(tree, &difed_left);
    node_destroy(tree, &difed_right);
    node_destroy(tree, &copy_left);
    node_destroy(tree, &copy_right);
    node_destroy(tree, &first);
    node_destroy(tree, &second);

    return DIF_ERROR;
}

dif_error_t dif_div(tree_t* tree, node_t* node, node_t** diffed_node)
{
    if (tree == NULL || node == NULL || diffed_node == NULL)
        return DIF_ERROR;

    node_t* difed_left = NULL;
    node_t* difed_right = NULL;
    node_t* copy_left = NULL;
    node_t* copy_right = NULL;
    node_t* copy_right_2 = NULL;

    node_t* first = NULL;
    node_t* second = NULL;
    node_t* numerator = NULL;
    node_t* denominator = NULL;

    if (dif_nodes(tree, node->left, &difed_left) == DIF_ERROR ||
        copy_node(tree, node->right, &copy_right) == DIF_ERROR ||
        copy_node(tree, node->left, &copy_left) == DIF_ERROR ||
        dif_nodes(tree, node->right, &difed_right) == DIF_ERROR ||
        copy_node(tree, node->right, &copy_right_2) == DIF_ERROR)
    {
        goto error;
    }

    if (oper_node_join_left_right(tree, NODE_MUL, difed_left, copy_right, &first) == DIF_ERROR)
    {
        difed_left = NULL;
        copy_right = NULL;
        goto error;
    }

    difed_left = NULL;
    copy_right = NULL;

    if (oper_node_join_left_right(tree, NODE_MUL, copy_left, difed_right, &second) == DIF_ERROR)
    {
        copy_left = NULL;
        difed_right = NULL;
        goto error;
    }

    copy_left = NULL;
    difed_right = NULL;

    if (oper_node_join_left_right(tree, NODE_SUB, first, second, &numerator) == DIF_ERROR)
    {
        first = NULL;
        second = NULL;
        goto error;
    }

    first = NULL;
    second = NULL;

    if (node_create_num(tree, &denominator, 2) == TREE_ERROR)
        goto error;

    if (oper_node_join_left_right(tree, NODE_DEG, copy_right_2, denominator, &denominator) == DIF_ERROR)
    {
        copy_right_2 = NULL;
        denominator = NULL;
        goto error;
    }

    copy_right_2 = NULL;
    denominator = NULL;

    if (oper_node_join_left_right(tree, NODE_DIV, numerator, denominator, diffed_node) == DIF_ERROR)
    {
        numerator = NULL;
        denominator = NULL;
        goto error;
    }

    return DIF_SUCCESS;

    error:
    node_destroy(tree, &difed_left);
    node_destroy(tree, &difed_right);
    node_destroy(tree, &copy_left);
    node_destroy(tree, &copy_right);
    node_destroy(tree, &copy_right_2);
    node_destroy(tree, &first);
    node_destroy(tree, &second);
    node_destroy(tree, &numerator);
    node_destroy(tree, &denominator);

    return DIF_ERROR;
}

dif_error_t dif_deg(tree_t* tree, node_t* node, node_t** diffed_node)
{
    if (tree == NULL || node == NULL || diffed_node == NULL)
        return DIF_ERROR;

    if (node->right == NULL || node->right->type != NODE_NUM)
    {
        #ifdef DEBUG
        tree->error |= DIF_INCORRECT_OPER;
        #endif

        return DIF_ERROR;
    }

    double degree = node->right->value.num;

    if (degree == 0)
    {
        if (node_create_num(tree, diffed_node, 0) == TREE_ERROR)
        {
            return  DIF_ERROR;
        }
        return DIF_SUCCESS;
    }

    if (degree == 1)
    {
        return dif_nodes(tree, node->left, diffed_node);
    }

    node_t* copy_left = NULL;
    node_t* difed_left = NULL;
    node_t* degree_node = NULL;
    node_t* power_node = NULL;
    node_t* mul_node = NULL;

    if (copy_node(tree, node->left, &copy_left) == DIF_ERROR ||
        dif_nodes(tree, node->left, &difed_left) == DIF_ERROR)
    {
        goto error;
    }

    if (node_create_num(tree, &degree_node, degree) == TREE_ERROR ||
        node_create_num(tree, &power_node, degree - 1) == TREE_ERROR)
    {
        goto error;
    }

    if (oper_node_join_left_right(tree, NODE_DEG, copy_left, power_node, &power_node) == DIF_ERROR)
    {
        copy_left = NULL;
        power_node = NULL;
        goto error;
    }

    copy_left = NULL;
    power_node = NULL;

    if (oper_node_join_left_right(tree, NODE_MUL, degree_node, power_node, &mul_node) == DIF_ERROR)
    {
        degree_node = NULL;
        power_node = NULL;
        goto error;
    }

    degree_node = NULL;
    power_node = NULL;

    if (oper_node_join_left_right(tree, NODE_MUL, mul_node, difed_left, diffed_node) == DIF_ERROR)
    {
        mul_node = NULL;
        difed_left = NULL;
        goto error;
    }

    return DIF_SUCCESS;

    error:
    node_destroy(tree, &copy_left);
    node_destroy(tree, &difed_left);
    node_destroy(tree, &degree_node);
    node_destroy(tree, &power_node);
    node_destroy(tree, &mul_node);

    return DIF_ERROR;
}