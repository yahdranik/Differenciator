#include "dif_common.h"
#include "../BIN_TREE/HEADERS/Tree_Common.h"
#include "../BIN_TREE/HEADERS/Tree_Init_Ops.h"


dif_error_t copy_node(tree_t* tree, node_t* node, node_t** new_node);
dif_error_t dif_oper(tree_t* tree, node_t** diffed_node, node_ops oper);
dif_error_t dif_nodes(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t oper_node_join_left_right(tree_t* tree, node_ops oper, node_t* left, node_t* right, node_t** new_node);