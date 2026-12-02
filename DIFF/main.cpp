#include "Diff.h"
#include "Simplify.h"
#include "../BIN_TREE/HEADERS/Tree_Common.h"
#include "../BIN_TREE/HEADERS/Tree_Fill_Ops.h"
#include "../BIN_TREE/HEADERS/Tree_Init_Ops.h"
#include "../BIN_TREE/HEADERS/Tree_Print_Ops.h"

// TODO: собрать в латех несколько состояний дерева и комментарии добавить как в учбенике
// TODO: убрать лишние скобки в печати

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

    TREE_DUMP(html, &tree);

    print_head_latex();
    print_latex(&tree, &tree);

    tree_t* diffed_tree = NULL;
    dif_tree(&tree, &diffed_tree);
    print_latex(&tree, diffed_tree);

    simplify_tree(diffed_tree);
    print_latex(&tree, diffed_tree);

    TREE_DUMP(html, diffed_tree);

    tree_destroy(&tree);
    tree_destroy(diffed_tree);

    print_tail_latex_and_compile(&tree);

    fclose(html);
    fclose(file_tree);
}
