#include "../HEADERS/Tree_Infix_Parsing.h"

node_t* General(tree_t* tree, char** pointer)
{
    node_t* node = Try_Get_Sum_Sub_Expression(tree, pointer);

    if (node == NULL || **pointer != '\0')
    {
        Syntax_Error(pointer);
        return NULL;
    }

    return node;
}


node_t* Try_Get_Sum_Sub_Expression(tree_t* tree, char** pointer)
{
    node_t* node_1 = Try_Get_Mul_Div_Expression(tree, pointer);

    if (node_1 == NULL) return NULL;

    while (**pointer == '+' || **pointer == '-')
    {
        char op = **pointer;
        (*pointer)++;

        node_t* node_2 = Try_Get_Mul_Div_Expression(tree, pointer);

        if (node_2 == NULL) return NULL;

        node_t* par_node = NULL;

        if (op == '+')
            node_create_oper(tree, &par_node, NODE_ADD);
        else
            node_create_oper(tree, &par_node, NODE_SUB);

        if (par_node == NULL) return NULL;

        par_node->left = node_1;
        par_node->right = node_2;

        node_1 = par_node;
    }

    return node_1;
}


node_t* Try_Get_Mul_Div_Expression(tree_t* tree, char** pointer)
{
    node_t* node_1 = Try_Get_Unary(tree, pointer);

    if (node_1 == NULL) return NULL;

    while (**pointer == '*' || **pointer == '/')
    {
        char op = **pointer;
        (*pointer)++;

        node_t* node_2 = Try_Get_Unary(tree, pointer);

        if (node_2 == NULL) return NULL;

        node_t* par_node = NULL;

        if (op == '*')
            node_create_oper(tree, &par_node, NODE_MUL);
        else
            node_create_oper(tree, &par_node, NODE_DIV);

        if (par_node == NULL) return NULL;

        par_node->left = node_1;
        par_node->right = node_2;

        node_1 = par_node;
    }

    return node_1;
}


node_t* Try_Get_Unary(tree_t* tree, char** pointer)
{
    if (**pointer == '-')
    {
        (*pointer)++;

        node_t* node_2 = Try_Get_Unary(tree, pointer);

        if (node_2 == NULL) return NULL;

        node_t* node_1 = NULL;
        node_create_num(tree, &node_1, 0);

        node_t* par_node = NULL;
        node_create_oper(tree, &par_node, NODE_SUB);

        if (node_1 == NULL || par_node == NULL) return NULL;

        par_node->left = node_1;
        par_node->right = node_2;

        return par_node;
    }

    return Try_Get_Power(tree, pointer);
}


node_t* Try_Get_Power(tree_t* tree, char** pointer)
{
    node_t* node_1 = Try_Get_Primary(tree, pointer);

    if (node_1 == NULL) return NULL;

    if (**pointer == '^')
    {
        (*pointer)++;

        node_t* node_2 = Try_Get_Unary(tree, pointer);

        if (node_2 == NULL) return NULL;

        node_t* par_node = NULL;
        node_create_oper(tree, &par_node, NODE_DEG);

        if (par_node == NULL) return NULL;

        par_node->left = node_1;
        par_node->right = node_2;

        return par_node;
    }

    return node_1;
}


node_t* Try_Get_Primary(tree_t* tree, char** pointer)
{
    if (**pointer == '(')
    {
        (*pointer)++;

        node_t* node = Try_Get_Sum_Sub_Expression(tree, pointer);

        if (node == NULL || **pointer != ')')
        {
            Syntax_Error(pointer);
            return NULL;
        }

        (*pointer)++;

        return node;
    }

    else if (isdigit((unsigned char)**pointer) || **pointer == '.')
    {
        return Try_Get_Number(tree, pointer);
    }

    for (size_t i = 0; i < COUNT_UNARY_FUNCS; i++)
    {
        if (strncmp(*pointer, func_names[i], strlen(func_names[i])) == 0)
            return Try_Get_Function(tree, pointer);
    }

    return Try_Get_Variable(tree, pointer);
}


node_t* Try_Get_Function(tree_t* tree, char** pointer)
{
    node_t* node = NULL;

    for (size_t i = 0; i < COUNT_UNARY_FUNCS; i++)
    {
        if (strncmp(*pointer, func_names[i], strlen(func_names[i])) == 0)
        {
            (*pointer) += strlen(func_names[i]);

            node_create_oper(tree, &node, func_ops[i]);

            break;
        }
    }

    if (node == NULL) return NULL;

    if (**pointer != '(')
    {
        Syntax_Error(pointer);
        return NULL;
    }

    (*pointer)++;

    node_t* node_2 = Try_Get_Sum_Sub_Expression(tree, pointer);

    if (node_2 == NULL || **pointer != ')')
    {
        Syntax_Error(pointer);
        return NULL;
    }

    (*pointer)++;

    node->left = node_2;

    return node;
}


node_t* Try_Get_Number(tree_t* tree, char** pointer)
{
    char* end = NULL;

    double val = strtod(*pointer, &end);

    if (end == *pointer)
    {
        Syntax_Error(pointer);
        return NULL;
    }

    *pointer = end;

    node_t* node = NULL;
    node_create_num(tree, &node, val);

    return node;
}


node_t* Try_Get_Variable(tree_t* tree, char** pointer)
{
    char var[MAX_VAR_NAME_LEN] = {};
    node_t* node = NULL;

    if (**pointer != 'x' && **pointer != 'y' && **pointer != 'z')
    {
        Syntax_Error(pointer);
        return NULL;
    }

    var[0] = **pointer;
    (*pointer)++;

    size_t i = 1;

    while (isdigit((unsigned char)**pointer) && i < MAX_VAR_NAME_LEN - 1)
    {
        var[i] = **pointer;
        (*pointer)++;
        i++;
    }

    node_create_var(tree, &node, var);

    return node;
}


void Syntax_Error(char** pointer)
{
    printf("Syntax error!\n");
    printf("NOT READEN STR: %s\n", *pointer);
}