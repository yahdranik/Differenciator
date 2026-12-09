#include <stdio.h>
#include "../../BIN_TREE/HEADERS/Tree_Common.h"

#define GNUPLOT_FILE_NAME "graphic_script.gnu"
const size_t MAX_LEN_STR = 256;

void print_plot(FILE* plot, tree_t* tree, node_t* node);
void print_plot_funcs(FILE* plot, tree_t* tree, node_t* node);
tree_error_t print_plot_nodes(FILE* plot, tree_t* tree, node_t* node);
tree_error_t print_plot_oper(FILE* plot, tree_t* tree, node_t* node);