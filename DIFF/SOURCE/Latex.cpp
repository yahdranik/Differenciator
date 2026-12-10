#include "../HEADERS/Latex.h"
#include "../HEADERS/Simplify.h"
#include "../HEADERS/Diff.h"
#include "../../BIN_TREE/HEADERS/Tree_Fill_Ops.h"
#include "../../BIN_TREE/HEADERS/Tree_Print_Ops.h"

tree_error_t print_latex_nodes(FILE* tex, tree_t* tree, node_t* node)
{
    if (node == NULL) return TREE_SUCCESS;

    bool brackets = need_brackets(node);
    if (brackets) fprintf(tex, "(");

    switch(node->type)
    {
        case NODE_NUM:
            fprintf(tex, "%lg", node->value.num);
            break;

        case NODE_VAR:
            fprintf(tex, "%s", node->value.str);
            break;

        case NODE_OPER:
            print_latex_oper(tex, tree, node);
            break;

        default:
            tree->error |= TREE_INCORRECT_NODE_TYPE;
            break;
    }

    if (brackets) fprintf(tex, ")");
    fflush(tex);
    return TREE_SUCCESS;
}

tree_error_t print_latex_oper(FILE* tex, tree_t* tree, node_t* node)
{
    if (tex == NULL) return TREE_ERROR;
    
    switch (node->value.oper)
    {
        case NODE_ADD:
            print_latex_nodes(tex, tree, node->left);
            fprintf(tex, " + ");
            print_latex_nodes(tex, tree, node->right);
            break;

        case NODE_SUB:
            print_latex_nodes(tex, tree, node->left);
            fprintf(tex, " - ");
            print_latex_nodes(tex, tree, node->right);
            break;

        case NODE_MUL:
            print_latex_nodes(tex, tree, node->left);
            fprintf(tex, " \\cdot ");
            print_latex_nodes(tex, tree, node->right);
            break;

        case NODE_DIV:
            fprintf(tex, "\\frac{");
            print_latex_nodes(tex, tree, node->left);
            fprintf(tex, "}{");
            print_latex_nodes(tex, tree, node->right);
            fprintf(tex, "}");
            break;

        case NODE_DEG:
            fprintf(tex, "{");
            print_latex_nodes(tex, tree, node->left);
            fprintf(tex, "}^{");
            print_latex_nodes(tex, tree, node->right);
            fprintf(tex, "}");
            break;

        case NODE_LOG:
            fprintf(tex, "\\log_{");
            print_latex_nodes(tex, tree, node->left);
            fprintf(tex, "}\\left(");
            print_latex_nodes(tex, tree, node->right);
            fprintf(tex, "\\right)");
            break;

        case NODE_LN:  
        case NODE_SIN: 
        case NODE_COS: 
        case NODE_TG: 
        case NODE_CTG: 
        case NODE_ARCSIN: 
        case NODE_ARCCOS: 
        case NODE_ARCTG: 
        case NODE_ARCCTG: 
        case NODE_EXP: 
        case NODE_SH: 
        case NODE_CH: 
        case NODE_TH:
            print_latex_funcs(tex, tree, node);
            break;

        default:
            tree->error |= TREE_INCORRECT_OPER;
            break;
    }

    return TREE_SUCCESS;
}

void print_head_latex()
{
    FILE* tex = fopen(LATEX_FILE, "a");
    if (tex == NULL) return;

    fprintf(tex, "%% Auto generate code\n\n\n");
    fprintf(tex, "\\documentclass{article}\n");
    fprintf(tex, "\\usepackage{amsmath}\n");
    fprintf(tex, "\\usepackage[utf8]{inputenc}\n"
                 "\\usepackage[T2A]{fontenc}\n"
                 "\\usepackage[russian]{babel}\n"
                 "\\usepackage{pdfpages}\n");
    fprintf(tex, "\\begin{document}\n");

    fclose(tex);
}

void print_tail_latex_and_compile(tree_t* tree)
{
    FILE* tex = fopen(LATEX_FILE, "a");
    if (tex == NULL) return;

    fprintf(tex, "\\end{document}\n");

    fflush(tex);
    if (system("pdflatex -output-directory=OUTPUT -interaction=nonstopmode -halt-on-error " LATEX_FILE) != 0)
    {
        printf("Latex compilation failed!\n");
        tree->error |= TREE_COMPILE_LATEX_FAIL;
    }

    fclose(tex);
}

void print_latex(tree_t* tree, tree_t* new_tree)
{
    FILE* tex = fopen(LATEX_FILE, "a");
    if (tex == NULL) return;

    fprintf(tex, "--> $");
    print_latex_nodes(tex, tree, new_tree->root);
    fprintf(tex, "$\\\\\n");

    fclose(tex);
}

int get_priority(node_t* node)
{
    if (node->type != NODE_OPER) return 4;

    node_ops op = node->value.oper;

    if (op == NODE_ADD || op == NODE_SUB) return 1;
    if (op == NODE_MUL || op == NODE_DIV) return 2;
    if (op == NODE_DEG)                   return 3;

    return 4;
}

bool need_brackets(node_t* node)
{
    if (node == NULL || node->parent == NULL) return false;

    node_t* parent = node->parent;

    if (parent->type != NODE_OPER) return false;
    if ((size_t) parent->value.oper >= COUNT_DIF_COMANDS) return false;

    node_ops parent_oper = parent->value.oper;
    bool is_left = (parent->left == node);

    if (parent_oper == NODE_DIV) return false;
    if (parent_oper == NODE_DEG && !is_left) return false;

    if (parent_oper == NODE_LOG || is_unary_oper(parent)) return false;

    if (node->type == NODE_NUM)
    {
        return node->value.num < 0 && (!is_left || parent_oper == NODE_DEG);
    }

    if (node->type != NODE_OPER) return false;
    if ((size_t) node->value.oper >= COUNT_DIF_COMANDS) return false;

    if (node->value.oper == NODE_DIV) return parent_oper == NODE_DEG;

    int priority = get_priority(node);
    int parent_priority = get_priority(parent);

    if (priority < parent_priority) return true;

    if (priority == parent_priority)
    {
        if (parent_oper == NODE_SUB && !is_left) return true;
        if (parent_oper == NODE_DEG && is_left)  return true;
    }

    return false;
}

void print_latex_funcs(FILE* tex, tree_t* tree, node_t* node)
{
    fprintf(tex, "\\operatorname{%s}\\left(", get_oper_string(node->value.oper));
    print_latex_nodes(tex, tree, node->left);
    fprintf(tex, "\\right)");
}


dif_error_t print_latex_directory(FILE* tex, tree_t* tree)
{
    if (tex == NULL || tree == NULL) return DIF_ERROR;

    for (size_t i = COUNT_BINARY_OPERS; i < COUNT_DIF_COMANDS; i++)
    {
        if (i == NODE_LOG) continue;

        node_t* node = NULL;
        node_t* diffed_node = NULL;

        if (node_create_oper(tree, &node, (node_ops) i) == TREE_ERROR) return DIF_ERROR;
        if (node_create_var(tree, &node->left,  "x") == TREE_ERROR)
        {
            node_destroy(tree, &node);
            return DIF_ERROR;
        }

        if (dif_comands[i](tree, node, &diffed_node) == DIF_ERROR) 
        {
            node_destroy(tree, &node);
            return DIF_ERROR;
        }

        if (simplify_nodes(tree, &diffed_node) == DIF_ERROR)
        {
            node_destroy(tree, &node);
            return DIF_ERROR;
        }
        set_parents(diffed_node, NULL);

        fprintf(tex, "$(\\operatorname{%s}(x))'  =   ", names_opers[i]);
        print_latex_nodes(tex, tree, diffed_node);
        fprintf(tex, "$\\\\\n\n");

        node_destroy(tree, &node);
        node_destroy(tree, &diffed_node);
    }

    return DIF_SUCCESS;
}

dif_error_t print_diffed_func(FILE* html, FILE* tex, tree_t* tree)
{
    if (tex == NULL || tree == NULL) return DIF_ERROR;

    tree_t* diffed_tree = NULL;

    if (dif_tree(tree, &diffed_tree) == DIF_ERROR) return DIF_ERROR;
    if (simplify_tree(tree, diffed_tree) == DIF_ERROR) return DIF_ERROR;

    if (print_latex_nodes(tex, tree, diffed_tree->root) == TREE_ERROR) return DIF_ERROR;

    TREE_DUMP(html, diffed_tree);

    tree_destroy(diffed_tree);
    free(diffed_tree);

    return DIF_SUCCESS;
}

dif_error_t print_pricol(FILE* html, tree_t* tree)
{
    print_head_latex();
    
    FILE* tex = fopen(LATEX_FILE, "a");
    if (tex == NULL) 
    {
        printf("TEX file dont open\n");
        return DIF_ERROR;
    }

    fprintf(tex, "\\section{Дифференцирование}\n"
                 "\\subsection{Производные некоторых элементарных функций}\n");

    print_latex_directory(tex, tree);

    fprintf(tex, "\\subsection{Детальный прям оч подробный разбор примеров}\n"
                 "Рассмотрим простейшую функцию и продифференцируем ее:\n\n$");
    print_latex_nodes(tex, tree, tree->root);
    fprintf(tex, "$\\\\\n");

    fflush(tex);
    fprintf(tex, "\nВ итоге получим:\n\n$");
    print_diffed_func(html, tex, tree);


    fprintf(tex, "$\n\nПример очевидный настолько, что с ним справится слепая бухая бабушка, параллельно смотря телик, "
                 "поэтому нет необходимости в его разборе.\n");
    fprintf(tex, "\\includepdf[pages=-]{graph.pdf}\n");
    fclose(tex);

    print_tail_latex_and_compile(tree);
    
    tree_destroy(tree);

    return DIF_SUCCESS;
}

