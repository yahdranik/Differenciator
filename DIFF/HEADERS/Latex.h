#ifndef LATEX_H
#define LATEX_H

#include <stdio.h>
#include "../../BIN_TREE/HEADERS/Tree_Common.h"

#define LATEX_FILE "OUTPUT/latex_code.tex"

tree_error_t print_latex_nodes(FILE* tex, tree_t* tree, node_t* node);
tree_error_t print_latex_oper(FILE* tex, tree_t* tree, node_t* node);
void print_latex_funcs(FILE* tex, tree_t* tree, node_t* node);
int get_priority(node_t* node);
bool need_brackets(node_t* node);

void print_head_latex(FILE* tex);
void print_tail_latex_and_compile(tree_t* tree, FILE* tex);
void print_latex_theory(FILE* tex);
tree_error_t print_latex_directory(FILE* tex, tree_t* tree);

const char* get_diff_step_comment(node_t* node);
void print_latex_diff_step(tree_t* tree, node_t* original, node_t* derivative, const char* variable, FILE* tex);
void print_diffed_func(FILE* tex, tree_t* tree, const char* variable);
void print_tangent(FILE* tex, tree_t* tree, const char* variable, double point);
void print_pricol(tree_t* tree, const char* variable, double point, bool plot_ok);

#endif