#ifndef INFIX_PARSING_H
#define INFIX_PARSING_H


#include <stdio.h>
#include <ctype.h>
#include "../../BIN_TREE/HEADERS/Tree_Common.h"
#include "../../BIN_TREE/HEADERS/Tree_Init_Ops.h"
#include "../../BIN_TREE/HEADERS/Tree_Fill_Ops.h"
#include "../../BIN_TREE/HEADERS/Tree_Print_Ops.h"

const size_t MAX_VAR_NAME_LEN = 32;

const char* const var_names[] = { "x", "y", "z" };
const size_t COUNT_VARS = 3;

const char* const func_names[] = { "sin", "cos", "tg", "ln", "arcsin", "arccos", "arctg" };
const node_ops func_ops[] = { NODE_SIN, NODE_COS, NODE_TG, NODE_LN, NODE_ARCSIN, NODE_ARCCOS, NODE_ARCTG };
const size_t COUNT_UNARY_FUNCS = 7;

node_t* General(tree_t* tree, char** pointer);
node_t* Try_Get_Sum_Sub_Expression(tree_t* tree, char** pointer);
node_t* Try_Get_Mul_Div_Expression(tree_t* tree, char** pointer);
node_t* Try_Get_Unary(tree_t* tree, char** pointer);
node_t* Try_Get_Power(tree_t* tree, char** pointer);
node_t* Try_Get_Primary(tree_t* tree, char** pointer);
node_t* Try_Get_Function(tree_t* tree, char** pointer);
node_t* Try_Get_Number(tree_t* tree, char** pointer);
node_t* Try_Get_Variable(tree_t* tree, char** pointer);

void Syntax_Error(char** pointer);


#endif