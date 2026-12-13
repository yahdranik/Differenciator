#include "../HEADERS/Plot.h"
#include "../../BIN_TREE/HEADERS/Tree_Common.h"
#include "../HEADERS/Latex.h"
#include "../HEADERS/Diff.h"

#include <math.h>
#include <stdlib.h>

const char* const gnuplot_func_names[] = {
    "", "", "", "", "", "", "log", "sin",
    "cos", "tan", "", "asin", "acos",
    "atan", "", "exp", "sinh", "cosh", "tanh"
};

double calculate_node(node_t* node, const char* variable, double point)
{
    if (node == NULL) return NAN;

    if (node->type == NODE_NUM) return node->value.num;

    if (node->type == NODE_VAR)
    {
        return (strcmp(node->value.str, variable) == 0) ? point : NAN;
    }

    double left  = calculate_node(node->left, variable, point);
    double right = calculate_node(node->right, variable, point);

    switch (node->value.oper)
    {
        case NODE_ADD:    return left + right;
        case NODE_SUB:    return left - right;
        case NODE_MUL:    return left * right;
        case NODE_DIV:    return left / right;
        case NODE_DEG:    return pow(left, right);
        case NODE_LOG:    return log(right) / log(left);
        case NODE_LN:     return log(left);
        case NODE_SIN:    return sin(left);
        case NODE_COS:    return cos(left);
        case NODE_TG:     return tan(left);
        case NODE_CTG:    return 1.0 / tan(left);
        case NODE_ARCSIN: return asin(left);
        case NODE_ARCCOS: return acos(left);
        case NODE_ARCTG:  return atan(left);
        case NODE_ARCCTG: return atan2(1.0, left);
        case NODE_EXP:    return exp(left);
        case NODE_SH:     return sinh(left);
        case NODE_CH:     return cosh(left);
        case NODE_TH:     return tanh(left);

        default:          return NAN;
    }
}

double calculate_derivative(tree_t* tree, const char* variable, double point)
{
    tree_t* diffed_tree = NULL;

    if (dif_tree(tree, &diffed_tree, variable, NULL) == DIF_ERROR) return NAN;

    double value = calculate_node(diffed_tree->root, variable, point);

    tree_destroy(diffed_tree);
    free(diffed_tree);

    return value;
}

tree_error_t print_plot(tree_t* tree, const char* variable, double point)
{
    FILE* plot = fopen(GNUPLOT_FILE_NAME, "w");
    if (plot == NULL) return TREE_ERROR;

    double function_value   = calculate_node(tree->root, variable, point);
    double derivative_value = calculate_derivative(tree, variable, point);

    fprintf(plot, "set terminal pdfcairo enhanced font \"Arial,12\"\n"
                  "set output \"OUTPUT/graph.pdf\"\n"
                  "set title \"График функции и касательной\"\n"
                  "set xlabel \"%s\"\n"
                  "set ylabel \"y\"\n"
                  "set xrange [-50:50]\n"
                  "set yrange [-50:50]\n"
                  "set grid\n", variable);

    fprintf(plot, "f(%s) = ", variable);
    print_plot_nodes(plot, tree, tree->root, variable);

    fprintf(plot, "\nplot f(x) with lines lw 2 lc rgb \"#9900ad\" title \"f(x)\"");

    if (isfinite(function_value) && isfinite(derivative_value))
    {
        fprintf(plot, ", \\\n     %.15g*x + %.15g with lines lw 2 lc rgb \"#008000\" "
                      "title \"касательная в точке %.5g\"",
                derivative_value, function_value - derivative_value * point, point);
    }

    fprintf(plot, "\nset output\n");
    fclose(plot);

    if (system("gnuplot " GNUPLOT_FILE_NAME) != 0)
    {
        printf("Gnuplot compilation failed\n");
        return TREE_ERROR;
    }

    return TREE_SUCCESS;
}

// В gnuplot (в отличие от LaTeX) дробь и степень сами не группируют, поэтому свои скобки
bool need_plot_brackets(node_t* node)
{
    if (node->parent == NULL) return false;

    node_t* parent = node->parent;

    if (parent->type != NODE_OPER || get_priority(parent) == 4) return false;

    if (node->type == NODE_NUM) return node->value.num < 0;

    if (node->type != NODE_OPER || get_priority(node) == 4) return false;

    int priority = get_priority(node);
    int parent_priority = get_priority(parent);

    if (priority < parent_priority) return true;

    return priority == parent_priority && (parent->right == node || parent->value.oper == NODE_DEG);
}

// Целые пишем как 2.0, иначе gnuplot делит нацело: 1/2 = 0
void print_plot_number(FILE* plot, double value)
{
    if (value == floor(value) && fabs(value) < 1e15)
    {
        fprintf(plot, "%.1f", value);
        return;
    }

    fprintf(plot, "%.15g", value);
}

tree_error_t print_plot_nodes(FILE* plot, tree_t* tree, node_t* node, const char* variable)
{
    if (node == NULL) return TREE_SUCCESS;

    bool brackets = need_plot_brackets(node);

    if (brackets) fprintf(plot, "(");

    switch (node->type)
    {
        case NODE_NUM:
            print_plot_number(plot, node->value.num);
            break;

        case NODE_VAR:
            fprintf(plot, "%s", node->value.str);
            break;

        case NODE_OPER:
            print_plot_oper(plot, tree, node, variable);
            break;

        default:
            tree->error |= TREE_INCORRECT_NODE_TYPE;
            break;
    }

    if (brackets) fprintf(plot, ")");

    return TREE_SUCCESS;
}

tree_error_t print_plot_oper(FILE* plot, tree_t* tree, node_t* node, const char* variable)
{
    switch (node->value.oper)
    {
        case NODE_ADD:
            print_plot_nodes(plot, tree, node->left, variable);
            fprintf(plot, " + ");
            print_plot_nodes(plot, tree, node->right, variable);
            break;

        case NODE_SUB:
            print_plot_nodes(plot, tree, node->left, variable);
            fprintf(plot, " - ");
            print_plot_nodes(plot, tree, node->right, variable);
            break;

        case NODE_MUL:
            print_plot_nodes(plot, tree, node->left, variable);
            fprintf(plot, "*");
            print_plot_nodes(plot, tree, node->right, variable);
            break;

        case NODE_DIV:
            print_plot_nodes(plot, tree, node->left, variable);
            fprintf(plot, " / ");
            print_plot_nodes(plot, tree, node->right, variable);
            break;

        case NODE_DEG:
            print_plot_nodes(plot, tree, node->left, variable);
            fprintf(plot, "**");
            print_plot_nodes(plot, tree, node->right, variable);
            break;

        case NODE_LOG:
            fprintf(plot, "(log(");
            print_plot_nodes(plot, tree, node->right, variable);
            fprintf(plot, ")/log(");
            print_plot_nodes(plot, tree, node->left, variable);
            fprintf(plot, "))");
            break;

        default:
            print_plot_funcs(plot, tree, node, variable);
            break;
    }

    return TREE_SUCCESS;
}

void print_plot_funcs(FILE* plot, tree_t* tree, node_t* node, const char* variable)
{
    switch (node->value.oper)
    {
        case NODE_CTG:
            fprintf(plot, "(1/tan(");
            print_plot_nodes(plot, tree, node->left, variable);
            fprintf(plot, "))");
            break;

        case NODE_ARCCTG:
            fprintf(plot, "atan2(1, ");
            print_plot_nodes(plot, tree, node->left, variable);
            fprintf(plot, ")");
            break;

        default:
            fprintf(plot, "%s(", gnuplot_func_names[node->value.oper]);
            print_plot_nodes(plot, tree, node->left, variable);
            fprintf(plot, ")");
            break;
    }
}
