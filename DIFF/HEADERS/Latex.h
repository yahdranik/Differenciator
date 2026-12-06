#ifndef LATEX_H
#define LATEX_H

#include "dif_common.h"

#define LATEX_FILE "OUTPUT/latex_code.tex"

tree_error_t print_latex_nodes(FILE* tex, tree_t* tree, node_t* node);
tree_error_t print_latex_oper (FILE* tex, tree_t* tree, node_t* node);
void print_latex_funcs(FILE* tex, tree_t* tree, node_t* node);
void print_latex(tree_t* tree, tree_t* new_tree);
int  get_priority(node_t* node);
bool need_brackets(node_t* node);

void print_head_latex();
void print_tail_latex_and_compile(tree_t* tree);
void print_latex_figure(FILE* tex, const char* name, const char* caption);

dif_error_t print_pricol(FILE* html, tree_t* tree);
dif_error_t print_diffed_func(FILE* html, FILE* tex, tree_t* tree);
dif_error_t print_latex_directory(FILE* tex, tree_t* tree);

#endif