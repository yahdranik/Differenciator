
#ifndef TREE_PRINT_OPS
#define TREE_PRINT_OPS

#include "Tree_Common.h"

#define OUTPUT_TEST_FILE "BIN_TREE/out_tree.txt"
#define LOG_FILE "BIN_TREE/tree_logs.log"
#define DOT_FILE "BIN_TREE/tree_graphiz.dot"
#define HTML_FILE "BIN_TREE/graph_tree_dump.html"
#define LATEX_FILE "BIN_TREE/latex_code.tex"

#define TREE_DUMP(html, tree) tree_dump(html, tree, __FILE__, __FUNCTION__, __LINE__)
#define PRINT_TREE_ERROR(code) fprintf(log, "\nCode: %d\n", code)
#define CHECK_TREE_ERROR(error, checked) ((error & checked) == checked)

// PROTOTYPES -------------------------------------------------

tree_error_t print_tree(FILE* file, tree_t* tree);
tree_error_t print_node(FILE* file, tree_t* tree, const node_t* node, size_t deep);

void tree_dump(FILE* html, const tree_t* tree, const char* file_name, const char* func_name, int line);
void create_tree_dot_file(FILE* dot, const tree_t* tree);
void create_nodes_dot_file(FILE* dot, const node_t* node);
void print_nodes_into_logs(FILE* log, const node_t* node);

const char* get_oper_string(node_ops oper);
tree_error_t print_node_value(FILE* file, const node_t* node);
void print_node_value_dot(FILE* file, const node_t* node);

void print_latex(tree_t* tree, tree_t* new_tree);
tree_error_t print_latex_nodes(FILE* tex, tree_t* tree, node_t* node);
tree_error_t print_latex_oper(FILE* tex, tree_t* tree, node_t* node);

void print_head_latex();
void print_tail_latex_and_compile(tree_t* tree);

#endif
