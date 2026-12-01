
// #include "../BIN_TREE/HEADERS/Tree_Init_Ops.h"
// #include "Diff.h"

// dif_error_t simplify_tree(tree_t* tree)
// {
//     if (tree == NULL) return DIF_ERROR;

//     if (simplify_nodes(tree, tree->root) == DIF_ERROR)
//     {
//         tree->error |= DIF_SIMPLIFY_FAIL;
//         return DIF_ERROR;
//     }

//     return DIF_SUCCESS;
// }

// dif_error_t simplify_nodes(tree_t* tree, node_t* node)
// {
//     if (tree == NULL) return DIF_ERROR;
//     if (node == NULL) return DIF_SUCCESS;

//     if (node->type != NODE_OPER)
//     {
//         return DIF_SUCCESS;
//     }

//     if (simplify_nodes(tree, node->left) == DIF_ERROR)
//     {
//         return DIF_ERROR;
//     }

//     if (simplify_nodes(tree, node->right) == DIF_ERROR)
//     {
//         return DIF_ERROR;
//     }

//     get_simplify_node(node);
// }

// dif_error_t get_simplify_node(tree_t* tree, node_t** node)
// {
//     if ((*node)->left->type == NODE_NUM && (*node)->right->type == NODE_NUM)
//     {
//         node_create_num(tree, node, (*node)->left->value.num + (*node)->right->value.num);
//     }
// }