#include "Diff.h"

diff_error_t copy_node(tree_t* tree, node_t* node, node_t** new_node)
{
    if (tree == NULL) return DIFF_ERROR;
    if (node == NULL)
    {
        *new_node = NULL;
        return DIFF_SUCCESS;
    }

    char* value_copy = strdup((char*)node->value);
    
    if (value_copy == NULL)
    {
        tree->error |= TREE_NOT_MEMORY;
        return DIFF_ERROR;
    }

    tree_error_t res_create = node_create(tree, new_node, value_copy);
    if (res_create == TREE_ERROR)
    {
        #ifdef DEBUG
        tree->error |= TREE_NODE_CREATE_FAIL;
        #endif

        free(value_copy);
        return DIFF_ERROR;
    }

    (*new_node)->type = node->type;

    if (copy_node(tree, node->left, &(*new_node)->left) == DIFF_ERROR)
    {
        node_destroy(tree, new_node, destroy_string_value);
        return DIFF_ERROR;
    }

    if (copy_node(tree, node->right, &(*new_node)->right) == DIFF_ERROR)
    {
        node_destroy(tree, new_node, destroy_string_value);
        return DIFF_ERROR;
    }

    return DIFF_SUCCESS;
}

diff_error_t diff_tree(tree_t* tree, tree_t** new_tree)
{
    if (tree == NULL) return DIFF_ERROR;

    diff_error_t res_diff = diff_nodes(tree, tree->root, (*new_tree)->root);
    if (res_diff == DIFF_ERROR)
    {
        return DIFF_ERROR;
    }

    return DIFF_SUCCESS;
}

diff_error_t diff_nodes(tree_t* tree, node_t* node, node_t** diffed_node)
{
    if (tree == NULL) return DIFF_ERROR;
    

}