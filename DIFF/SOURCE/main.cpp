#include "../HEADERS/Latex.h"
#include "../../BIN_TREE/HEADERS/Tree_Fill_Ops.h"
#include "../../BIN_TREE/HEADERS/Tree_Init_Ops.h"
#include "../../BIN_TREE/HEADERS/Tree_Print_Ops.h"

int main()
{
    tree_t tree = {};

    FILE* file_tree = fopen(INPUT_TEST_FILE, "r");
    if (file_tree == NULL) return -1;

    FILE* html = fopen(HTML_FILE, "w");
    if (html == NULL) return -1;

    if (tree_init(&tree) == TREE_ERROR)
    {
        printf("Init failed\n");
        return -1;
    }    
    if (fill_tree(file_tree, &tree, INPUT_TEST_FILE) == TREE_ERROR)
    {
        printf("Filling failed\n");
        return -1;
    }

    print_pricol(html, &tree);

    fclose(html);
    fclose(file_tree);
}


