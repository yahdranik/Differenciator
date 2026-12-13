#include "../HEADERS/Latex.h"
#include "../HEADERS/Simplify.h"
#include "../HEADERS/Diff.h"
#include "../../BIN_TREE/HEADERS/Tree_Fill_Ops.h"
#include "../../BIN_TREE/HEADERS/Tree_Print_Ops.h"
#include "../HEADERS/Plot.h"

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

void print_head_latex(FILE* tex)
{
    fprintf(tex, "%% Auto generate code\n\n\n");
    fprintf(tex, "\\documentclass{article}\n");
    fprintf(tex, "\\usepackage{amsmath}\n");
    fprintf(tex, "\\usepackage[utf8]{inputenc}\n"
                 "\\usepackage{graphicx}\n"
                 "\\usepackage[T2A]{fontenc}\n"
                 "\\usepackage[russian]{babel}\n");
    fprintf(tex, "\\begin{document}\n");
}

void print_tail_latex_and_compile(tree_t* tree, FILE* tex)
{
    fprintf(tex, "\\end{document}\n");
    fclose(tex);
    if (system("pdflatex -output-directory=OUTPUT -interaction=nonstopmode -halt-on-error " LATEX_FILE) != 0)
    {
        printf("Latex compilation failed!\n");
        tree->error |= TREE_COMPILE_LATEX_FAIL;
    }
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


tree_error_t print_latex_directory(FILE* tex, tree_t* tree)
{
    if (tex == NULL || tree == NULL) return TREE_ERROR;

    for (size_t i = COUNT_BINARY_OPERS; i < COUNT_DIF_COMANDS; i++)
    {
        if (i == NODE_LOG) continue;

        node_t* node = NULL;
        node_t* diffed_node = NULL;

        if (node_create_oper(tree, &node, (node_ops) i) == TREE_ERROR) return TREE_ERROR;
        if (node_create_var(tree, &node->left,  "x") == TREE_ERROR)
        {
            node_destroy(tree, &node);
            return TREE_ERROR;
        }

        if (dif_comands[i](tree, node, &diffed_node, "x", NULL) == DIF_ERROR)
        {
            node_destroy(tree, &node);
            return TREE_ERROR;
        }

        if (simplify_nodes(tree, &diffed_node) == DIF_ERROR)
        {
            node_destroy(tree, &node);
            return TREE_ERROR;
        }
        set_parents(diffed_node, NULL);

        fprintf(tex, "$(\\operatorname{%s}(x))'  =   ", names_opers[i]);
        print_latex_nodes(tex, tree, diffed_node);
        fprintf(tex, "$\\\\\n\n");

        node_destroy(tree, &node);
        node_destroy(tree, &diffed_node);
    }

    return TREE_SUCCESS;
}

void print_diffed_func(FILE* tex, tree_t* tree, const char* variable)
{
    tree_t* diffed_tree = NULL;

    if (dif_tree(tree, &diffed_tree, variable, tex) == DIF_ERROR) return;

    simplify_tree(tree, diffed_tree);

    fprintf(tex, "\\subsection{Итоговая производная}\n"
                 "\\[\nf'(%s) = ", variable);
    print_latex_nodes(tex, diffed_tree, diffed_tree->root);
    fprintf(tex, "\n\\]\n");

    tree_destroy(diffed_tree);
    free(diffed_tree);
}

void print_pricol(tree_t* tree, const char* variable, double point, bool plot_ok)
{
    FILE* tex = fopen(LATEX_FILE, "w");
    if (tex == NULL) return;

    print_head_latex(tex);

    print_latex_theory(tex);
    print_latex_directory(tex, tree);

    fprintf(tex, "\\section{Исследование функции}\n"
                 "\\subsection{Исходная функция}\n"
                 "\\[\nf(%s) = ", variable);
    print_latex_nodes(tex, tree, tree->root);
    fprintf(tex, "\n\\]\n");

    fprintf(tex, "\\subsection{Крайне детально описанный разбор дифференцирования функции}\n");
    print_diffed_func(tex, tree, variable);

    fprintf(tex, "\\subsection{Уравнение касательной}\n");
    print_tangent(tex, tree, variable, point);

    if (plot_ok)
    {
        fprintf(tex, "\\begin{figure}[h!]\n"
                     "\\centering\n"
                     "\\includegraphics[width=0.85\\textwidth]{OUTPUT/graph.pdf}\n"
                     "\\caption{График функции и шедевро касательной}\n"
                     "\\end{figure}\n");
    }

    print_tail_latex_and_compile(tree, tex);
}

void print_latex_theory(FILE* tex)
{
    fprintf(tex, "\\section{Теоретические сведения}\n"
                 "Производная функции показывает скорость изменения функции в данной точке, ну это капец, если вы не знали.\n\n"
                 "Основные правила дифференцирования, которые отчеканит даже бухая беззубая бабушка:\n"
                 "\\begin{align*}\n"
                 "(C)' &= 0, \\\\\n"
                 "(x)' &= 1, \\\\\n"
                 "(u+v)' &= u' + v', \\\\\n"
                 "(u-v)' &= u' - v', \\\\\n"
                 "(uv)' &= u'v + uv', \\\\\n"
                 "\\left(\\frac{u}{v}\\right)' &= \\frac{u'v - uv'}{v^2}, \\\\\n"
                 "(u^n)' &= nu^{n-1}u'.\n"
                 "\\end{align*}\n\n"
                 "Производные наиэлементарнейших функций:\\\\\n\n");
}

const char* get_diff_step_comment(node_t* node)
{
    switch (node->value.oper)
    {
        case NODE_ADD:
        case NODE_SUB:
            return "Очевидно, что:";

        case NODE_MUL:
            return "Вообще нетрудно догадаться, что:";

        case NODE_DIV:
            return "Вполне очевидный шаг, который в принципе можно было вообще не расписывать:";

        case NODE_DEG:
            return "Как можно заметить:";

        case NODE_LOG:
            return "Посчитаем в уме:";

        default:
            return "Очередной детский лепет:";
    }
}

void print_latex_diff_step(tree_t* tree, node_t* original, node_t* derivative, const char* variable, FILE* tex)
{
    node_t* original_copy = NULL;
    node_t* derivative_copy = NULL;

    copy_node(tree, original, &original_copy);
    copy_node(tree, derivative, &derivative_copy);

    simplify_nodes(tree, &derivative_copy);

    set_parents(original_copy, NULL);
    set_parents(derivative_copy, NULL);

    fprintf(tex, "\\par\\noindent %s\n"
                 "\\[\n\\left(", get_diff_step_comment(original));
    print_latex_nodes(tex, tree, original_copy);
    fprintf(tex, "\\right)'_{%s} = ", variable);
    print_latex_nodes(tex, tree, derivative_copy);
    fprintf(tex, "\n\\]\n");

    node_destroy(tree, &original_copy);
    node_destroy(tree, &derivative_copy);
}

void print_tangent(FILE* tex, tree_t* tree, const char* variable, double point)
{
    double function_value   = calculate_node(tree->root, variable, point);
    double derivative_value = calculate_derivative(tree, variable, point);

    if (!isfinite(function_value) || !isfinite(derivative_value))
    {
        fprintf(tex, "Функция или её производная не определены в точке $%s = %lg$.\n", variable, point);
        return;
    }

    double tangent_b = function_value - derivative_value * point;

    fprintf(tex, "Точка касания: $a = %lg$.\n"
                 "Уравнение касательной $y = f(a) + f'(a)(%s - a)$:\n"
                 "\\[\ny = %lg %s %lg\\cdot(%s %s %lg)\n\\]\n"
                 "В виде $y = kx + b$:\n"
                 "\\[\ny = %lg\\cdot %s %s %lg\n\\]\n", point, variable,
            function_value, (derivative_value >= 0) ? "+" : "-", fabs(derivative_value),
            variable, (point >= 0) ? "-" : "+", fabs(point),
            derivative_value, variable, (tangent_b >= 0) ? "+" : "-", fabs(tangent_b));
}