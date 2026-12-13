#include "../HEADERS/Latex.h"
#include "../HEADERS/Plot.h"
#include "../../BIN_TREE/HEADERS/Tree_Infix_Parsing.h"
#include "../../BIN_TREE/HEADERS/Tree_Init_Ops.h"
#include "../../BIN_TREE/HEADERS/Tree_Print_Ops.h"


int main(void)
{
    tree_t tree = {};

    FILE* file_tree = fopen(INPUT_TEST_FILE, "r");
    if (file_tree == NULL)
    {
        perror("File don't open");
        return -1;
    }

    char* buffer = NULL;
    tree_error_t res_read = read_from_file(file_tree, &tree, &buffer, INPUT_TEST_FILE);

    fclose(file_tree);

    if (res_read == TREE_ERROR)
    {
        printf("Reading from file failed\n");
        return -1;
    }

    buffer[strcspn(buffer, "\r\n")] = '\0';

    char* pointer = buffer;
    tree.root = General(&tree, &pointer);

    free(buffer);

    if (tree.root == NULL)
    {
        printf("Parsing failed\n");
        return -1;
    }

    tree_set_parents(&tree);

    char variable[MAX_LEN_STR] = {};
    double point = 0;

    printf("Enter variable and tangent point (for example: x 3): ");

    if (scanf("%255s %lf", variable, &point) != 2)
    {
        tree_destroy(&tree);
        return -1;
    }

    bool plot_ok = (print_plot(&tree, variable, point) == TREE_SUCCESS);

    print_pricol(&tree, variable, point, plot_ok);

    tree_destroy(&tree);

    return 0;
}