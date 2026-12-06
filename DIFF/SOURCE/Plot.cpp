#include "../HEADERS/Plot.h"
#include "../../BIN_TREE/HEADERS/Tree_Common.h"

const char* const gnuplot_func_names[] = {"", "", "", "", "", "", "log", "sin", 
                                          "cos", "tan", "", "asin", "acos", 
                                          "atan", "", "exp", "sinh", "cosh", "tanh"};

dif_error_t print_gnuplot_node(FILE* gnu, node_t* node)
{
    if (gnu == NULL || node == NULL) return DIF_ERROR:

    switch (node->type)
    {
        case NODE_NUM:
            fprintf(gnu, "(%f)", node->value.num);
            return DIF_SUCCESS;
    }
}
void print_plot(FILE* gnu, node_t* node)
{
    fprintf(gnu, "set title \"График данной функции\" "
                 "set xlabel \"x\""
                 "set ylabel \"y\""
                 "set xrange [-20:20]"
                 "set yrange [-20:20]"
                 "set grid");

    fprintf(gnu, "f(x) = %s", get_str_from_nodes(node));
}

char* det_str_from_nodes(node_t* node)
{
    if (node == NULL) return NULL;

    char buffer[MAX_LEN_STR] = {};


}