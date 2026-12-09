#include "../HEADERS/Plot.h"
#include "../../BIN_TREE/HEADERS/Tree_Common.h"
#include "../HEADERS/Latex.h"

const char* const gnuplot_func_names[] = {"", "", "", "", "", "", "log", "sin", 
                                          "cos", "tan", "", "asin", "acos", 
                                          "atan", "", "exp", "sinh", "cosh", "tanh"};

void print_plot(FILE* plot, tree_t* tree, node_t* node)
{
    fprintf(plot,"set terminal pdfcairo enhanced font \"Arial,12\"\n"
                 "set output \"OUTPUT/graph.pdf\"\n"
                 "set title \"График данной функции\" \n"
                 "set xlabel \"x\"\n"
                 "set ylabel \"y\"\n"
                 "set xrange [-50:50]\n"
                 "set yrange [-50:50]\n"
                 "set grid\n");
    fprintf(plot, "f(x) = ");
    print_plot_nodes(plot, tree, node);
    fprintf(plot, "\nplot f(x) with lines lw 2 lc rgb \"#9900ad\" title \" y = 2x клянусь\" \nset output\n");
    fclose(plot);

    if (system("gnuplot INPUT/graphic_script.gnu") != 0)
    {
        printf("Compile pdg GNUPLOT failed\n");
    }
}

tree_error_t print_plot_nodes(FILE* plot, tree_t* tree, node_t* node)
{
    if (node == NULL) return TREE_SUCCESS;

    bool brackets = need_brackets(node);
    if (brackets) fprintf(plot, "(");

    switch(node->type)
    {
        case NODE_NUM:
            fprintf(plot, "%lg", node->value.num);
            break;

        case NODE_VAR:
            fprintf(plot, "%s", node->value.str);
            break;

        case NODE_OPER:
            print_plot_oper(plot, tree, node);
            break;

        default:
            tree->error |= TREE_INCORRECT_NODE_TYPE;
            break;
    }

    if (brackets) fprintf(plot, ")");
    fflush(plot);
    return TREE_SUCCESS;
}

tree_error_t print_plot_oper(FILE* plot, tree_t* tree, node_t* node)
{
    if (plot == NULL) return TREE_ERROR;
    
    switch (node->value.oper)
    {
        case NODE_ADD:
            print_plot_nodes(plot, tree, node->left);
            fprintf(plot, " + ");
            print_plot_nodes(plot, tree, node->right);
            break;

        case NODE_SUB:
            print_plot_nodes(plot, tree, node->left);
            fprintf(plot, " - ");
            print_plot_nodes(plot, tree, node->right);
            break;

        case NODE_MUL:
            print_plot_nodes(plot, tree, node->left);
            fprintf(plot, "*");
            print_plot_nodes(plot, tree, node->right);
            break;

        case NODE_DIV:
            print_plot_nodes(plot, tree, node->left);
            fprintf(plot, " / ");
            print_plot_nodes(plot, tree, node->right);
            break;

        case NODE_DEG:
            print_plot_nodes(plot, tree, node->left);
            fprintf(plot, "**");
            print_plot_nodes(plot, tree, node->right);
            break;

        case NODE_LOG:
            fprintf(plot, "ln(");
            print_plot_nodes(plot, tree, node->right);
            fprintf(plot, ")/ln(");
            print_plot_nodes(plot, tree, node->left);
            fprintf(plot, ")");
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
            print_plot_funcs(plot, tree, node);
            break;

        default:
            tree->error |= TREE_INCORRECT_OPER;
            break;
    }

    return TREE_SUCCESS;
}

void print_plot_funcs(FILE* plot, tree_t* tree, node_t* node)
{
    fprintf(plot, "%s(", gnuplot_func_names[node->value.oper]);
    print_plot_nodes(plot, tree, node->left);
    fprintf(plot, ")");
}