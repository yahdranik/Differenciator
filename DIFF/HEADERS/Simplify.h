#ifndef SIMPLIFY_H
#define SIMPLIFY_H

#include "dif_common.h"

dif_error_t simplify_tree(tree_t* tree, tree_t* simp_tree);
dif_error_t simplify_nodes(tree_t* tree, node_t** node);
dif_error_t get_simplify_node(tree_t* tree, node_t** node);
dif_error_t simplify_consts(tree_t* tree, node_t** node);
dif_error_t simplify_neutral(tree_t* tree, node_t** node);
dif_error_t node_to_child(tree_t* tree, node_t** node, node_t** child);
dif_error_t node_to_num(tree_t* tree, node_t** node, double value);
bool is_num_value(node_t* node, double value);

#endif