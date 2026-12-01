
#include "../HEADERS/Tree_Print_Ops.h"

int counter_dumps = 0;

const char* get_oper_string(node_ops oper)
{
    switch (oper)
    {
        case NODE_ADD:
            return "+";

        case NODE_DIV:
            return "/";

        case NODE_MUL:
            return "*";

        case NODE_SUB:
            return "-";

        case NODE_DEG:
            return "^";

        default:
            return NULL;
    }
}

const char* get_node_type_string(const node_t* node)
{
    switch (node->type)
    {
        case NODE_NUM:
            return "NUM";
        
        case NODE_VAR:
            return "VAR";
        
        case NODE_OPER:
            return "OPER";
        
        default:
            return NULL;
    }
}

tree_error_t print_node_value(FILE* file, const node_t* node)
{
    if (file == NULL || node == NULL)
    {
        return TREE_ERROR;
    }

    switch (node->type)
    {
        case NODE_NUM:
            fprintf(file, "\"%.17g\"", node->value.num);
            break;

        case NODE_VAR:
            if (node->value.str == NULL)
            {
                return TREE_ERROR;
            }

            fprintf(file, "\"%s\"", node->value.str);
            break;

        case NODE_OPER:
        {
            const char* oper = get_oper_string(node->value.oper);

            if (oper == NULL)
            {
                return TREE_ERROR;
            }

            fprintf(file, "\"%s\"", oper);
            break;
        }

        default:
            return TREE_ERROR;
    }

    return TREE_SUCCESS;
}

void print_node_value_dot(FILE* file, const node_t* node)
{
    if (file == NULL || node == NULL)
    {
        return;
    }

    switch (node->type)
    {
        case NODE_NUM:
            fprintf(file, "%.17g", node->value.num);
            break;

        case NODE_VAR:
            fprintf(file, "%s", node->value.str);
            break;

        case NODE_OPER:
        {
            const char* oper = get_oper_string(node->value.oper);

            if (oper != NULL)
            {
                fprintf(file, "%s", oper);
            }

            break;
        }

        default:
            fprintf(file, "UNKNOWN");
            break;
    }
}

tree_error_t print_tree(FILE* file, tree_t* tree)
{
    if (tree == NULL)
    {
        return TREE_ERROR;
    }

    if (file == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_FILE_NOT_OPEN;
        #endif

        printf("File don`t open\n");
        return TREE_ERROR;
    }

    if (tree->root == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_NODE_NULL_ADRESS;
        #endif

        return TREE_ERROR;
    }

    size_t deep = 0;

    tree_error_t res_print_nodes = print_node(file, tree, tree->root, deep);

    if (res_print_nodes == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    return TREE_SUCCESS;
}

tree_error_t print_node(FILE* file, tree_t* tree, const node_t* node, size_t deep)
{
    if (tree == NULL)
    {
        return TREE_ERROR;
    }

    if (node == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_NODE_NULL_ADRESS;
        #endif

        return TREE_ERROR;
    }

    if (file == NULL)
    {
        #ifdef DEBUG
        tree->error |= TREE_FILE_NOT_OPEN;
        #endif

        return TREE_ERROR;
    }

    if ((node->left == NULL && node->right != NULL) ||
        (node->right == NULL && node->left != NULL))
    {
        #ifdef DEBUG
        tree->error |= TREE_INCORRECT_NODE;
        #endif

        return TREE_ERROR;
    }

    fprintf(file, "%*s(", (int) deep, " ");

    tree_error_t res_print_value = print_node_value(file, node);

    if (res_print_value == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    fprintf(file, "\n");

    if (node->left == NULL && node->right == NULL)
    {
        fprintf(file, "%*s)\n", (int) deep, " ");
        return TREE_SUCCESS;
    }

    tree_error_t res_print_left = print_node(file, tree, node->left, deep + 4);
    tree_error_t res_print_right = print_node(file, tree, node->right, deep + 4);

    if (res_print_left == TREE_ERROR || res_print_right == TREE_ERROR)
    {
        return TREE_ERROR;
    }

    fprintf(file, "%*s)\n", (int) deep, " ");

    return TREE_SUCCESS;
}


#ifdef DEBUG

void create_nodes_dot_file(FILE* dot, const node_t* node)
{
    if (dot == NULL || node == NULL)
    {
        return;
    }
    const char* color = "#a094ef";
    if (node->type == NODE_NUM) color = "#7bcae3";
    if (node->type == NODE_VAR) color = "#efc87f";

    fprintf(dot, "n%p [fillcolor=\"%s\", label=<<table border=\"0\" cellborder=\"0\" cellspacing=\"0\" cellpadding=\"4\">\n"
                 "<tr>"
                 "  <td colspan=\"2\" border=\"1\" sides=\"b\">%p</td>\n"
                 "</tr>\n"
                 "<tr>"
                 "  <td colspan=\"2\" border=\"1\" sides=\"b\"><b>%s</b></td>\n"
                 "</tr>\n"
                 "<tr>"
                 "  <td colspan=\"2\" border=\"1\" sides=\"b\"><b>", node, color, node, get_node_type_string(node));
    print_node_value_dot(dot, node);
    fprintf(dot, "</b></td>\n"
                 "</tr>\n"
                 "<tr>"
                 "  <td border=\"1\" sides=\"r\"><b>LEFT:</b> %p</td>\n"
                 "  <td><b>RIGHT:</b> %p</td>\n"
                 "</tr>\n"
                 "</table>>];\n", node->left, node->right);

    if (node->left == NULL && node->right == NULL)
    {
        return;
    }

    create_nodes_dot_file(dot, node->left);
    create_nodes_dot_file(dot, node->right);

    fprintf(dot, "n%p -> n%p;\n", node, node->left);
    fprintf(dot, "n%p -> n%p;\n", node, node->right);
}

void create_tree_dot_file(FILE* dot, const tree_t* tree)
{
    if (dot == NULL || tree == NULL)
    {
        return;
    }

    fprintf(dot, "/* Auto generate code */\n\n");
    fprintf(dot, "digraph G {\n");
    fprintf(dot, "bgcolor=\"#fbecff\";\n"
                 "forcelabels=true;\n"
                 "ordering=out;\n"
                 "nodesep=1.;\n"
                 "ranksep=1.;\n");
    fprintf(dot, "node [fontsize=12, shape=box, style=\"filled, rounded\", color=\"#4a3056\", fontname=\"DejaVu Sans\"];\n");
    fprintf(dot, "edge [labelfloat=false];\n\n");

    create_nodes_dot_file(dot, tree->root);

    fprintf(dot, "}\n");
}

void print_nodes_into_logs(FILE* log, const node_t* node)
{
    if (log == NULL || node == NULL)
    {
        return;
    }

    fprintf(log, "node [ %p ]\n"
                 "value: ", node);

    print_node_value_dot(log, node);

    fprintf(log, "\n"
                 "left node [ %p ]\n"
                 "right node [ %p ]\n\n\n", node->left, node->right);

    print_nodes_into_logs(log, node->left);
    print_nodes_into_logs(log, node->right);
}

void tree_dump(FILE* html, const tree_t* tree, const char* file_name, const char* func_name, int line)
{
    if (html == NULL || tree == NULL)
    {
        return;
    }

    FILE* log = fopen(LOG_FILE, "w");
    if (log == NULL)
    {
        return;
    }

    fprintf(log, "Dump was summoned in\n"
                 "      file: == %s ==\n"
                 "      function: == %s ==\n"
                 "      line: == %d ==\n",
                 file_name, func_name, line);

    fflush(log);
    fprintf(log, "\nCurrent parametres:\n");
    fprintf(log, "====== struct TREE_T ======\n"
                 "       tree: [%p]\n"
                 "       root: [%p]\n\n\n",
                 tree, tree->root);

    fprintf(log, "===== DATA =====\n");

// PRINT DATA -------------------------------------------------

    print_nodes_into_logs(log, tree->root);

// GRAPHIC DUMP -----------------------------------------------

    FILE* dot = fopen(DOT_FILE, "w");

    if (dot != NULL)
    {
        create_tree_dot_file(dot, tree);
        fclose(dot);
    }

    char file_name_listing[1000] = {};
    char script[1030] = {};

    snprintf(file_name_listing, sizeof(file_name_listing), "report/tree%d.png", counter_dumps);
    snprintf(script, sizeof(script), "dot -Tpng " DOT_FILE " -o BIN_TREE/%s", file_name_listing);
    system(script);

// HTML -------------------------------------------------------

    fflush(log);

    FILE* text_file = fopen(LOG_FILE, "r");

    fprintf(html, "<img src=\"%s\" width=\"50%%\" alt=\"Dump %d\">\n", file_name_listing, counter_dumps);
    fprintf(html, "<pre>\n");

    if (text_file != NULL)
    {
        int c = 0;
        while ((c = fgetc(text_file)) != EOF)
        {
            fprintf(html, "%c", c);
        }

        fclose(text_file);
    }

    fprintf(html, "</pre>\n");
    fclose(log);
    counter_dumps++;
}

#endif


tree_error_t print_latex_nodes(FILE* tex, tree_t* tree, node_t* node)
{
    if (node == NULL) return TREE_SUCCESS;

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

    return TREE_SUCCESS;
}

tree_error_t print_latex_oper(FILE* tex, tree_t* tree, node_t* node)
{
    if (tex == NULL) return TREE_ERROR;

    switch (node->value.oper)
    {
        case NODE_ADD:
            fprintf(tex, "(");
            print_latex_nodes(tex, tree, node->left);
            fprintf(tex, " + ");
            print_latex_nodes(tex, tree, node->right);
            fprintf(tex, ")");
            break;

        case NODE_SUB:
            fprintf(tex, "(");
            print_latex_nodes(tex, tree, node->left);
            fprintf(tex, " - ");
            print_latex_nodes(tex, tree, node->right);
            fprintf(tex, ")");
            break;

        case NODE_MUL:
            fprintf(tex, "(");
            print_latex_nodes(tex, tree, node->left);
            fprintf(tex, " \\cdot ");
            print_latex_nodes(tex, tree, node->right);
            fprintf(tex, ")");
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

    fprintf(tex, "\\documentclass{article}\n");
    fprintf(tex, "\\usepackage{amsmath}\n");
    fprintf(tex, "\\begin{document}\n");

    fclose(tex);
}

void print_tail_latex_and_compile(tree_t* tree)
{
    FILE* tex = fopen(LATEX_FILE, "a");
    if (tex == NULL) return;

    fprintf(tex, "\\end{document}\n");

    fflush(tex);
    if (system("pdflatex -output-directory=BIN_TREE -interaction=nonstopmode -halt-on-error BIN_TREE/latex_code.tex") != 0)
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

    // print_latex_phrases(); скоро будт
    fprintf(tex, "$");
    print_latex_nodes(tex, tree, new_tree->root);
    fprintf(tex, "$\\\\\n");

    fclose(tex);
}