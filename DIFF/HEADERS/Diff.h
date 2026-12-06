#ifndef DIFF_H
#define DIFF_H

#include "dif_common.h"

dif_error_t copy_node(tree_t* tree, node_t* node, node_t** new_node);
dif_error_t dif_tree (tree_t* tree, tree_t** new_tree);
dif_error_t dif_nodes(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_oper (tree_t* tree, node_t* node, node_t** diffed_node);

dif_error_t dif_add(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_sub(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_mul(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_div(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_deg(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_deg_num(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_deg_oper(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_log(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_ln(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_sin(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_cos(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_tg(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_ctg(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_arcsin(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_arccos(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_arctg(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_arcctg(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_exp(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_sh(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_ch(tree_t* tree, node_t* node, node_t** diffed_node);
dif_error_t dif_th(tree_t* tree, node_t* node, node_t** diffed_node);

dif_error_t (*dif_comands[])(tree_t*, node_t*, node_t**) = {dif_add, dif_sub, dif_div, dif_mul, dif_deg,
                                                            dif_log, dif_ln, dif_sin, dif_cos, dif_tg, dif_ctg,
                                                            dif_arcsin, dif_arccos, dif_arctg, dif_arcctg,
                                                            dif_exp, dif_sh, dif_ch, dif_th};

#endif
