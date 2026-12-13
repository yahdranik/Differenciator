
#ifndef PLOT_H
#define PLOT_H
 
#include <stdio.h>
#include "../../BIN_TREE/HEADERS/Tree_Common.h"
 
#define GNUPLOT_FILE_NAME "INPUT/graphic_script.gnu"
 
const size_t MAX_LEN_STR = 256;
 
tree_error_t print_plot(tree_t* tree, const char* variable, double point);
void print_plot_funcs(FILE* plot, tree_t* tree, node_t* node, const char* variable);
void print_plot_number(FILE* plot, double value);
bool need_plot_brackets(node_t* node);
tree_error_t print_plot_nodes(FILE* plot, tree_t* tree, node_t* node, const char* variable);
tree_error_t print_plot_oper(FILE* plot, tree_t* tree, node_t* node, const char* variable);
 
double calculate_node(node_t* node, const char* variable, double point);
double calculate_derivative(tree_t* tree, const char* variable, double point);
 
#endif
 