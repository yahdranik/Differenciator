#ifndef DIF_DSL_H
#define DIF_DSL_H

#define L(n) ((n)->left)
#define R(n) ((n)->right)
#define OUT (*diffed_node)

#define _OP(op) do {                                                            \
    if (node_create_oper(tree, diffed_node, (op)) == TREE_ERROR)                \
    {                                                                           \
        node_destroy(tree, diffed_node);                                        \
        return DIF_ERROR;                                                       \
    }                                                                           \
} while(0)                                                                      

#define _SUB_OP(op, slot) do {                                                  \
    if (node_create_oper(tree, (slot), (op)) == TREE_ERROR)                     \
    {                                                                           \
        node_destroy(tree, diffed_node);                                        \
        return DIF_ERROR;                                                       \
    }                                                                           \
} while(0)

#define _SUB_VAR(var, slot) do {                                                \
    if (node_create_var(tree, (slot), (var)) == TREE_ERROR)                     \
    {                                                                           \
        node_destroy(tree, diffed_node);                                        \
        return DIF_ERROR;                                                       \
    }                                                                           \
} while(0)

#define _CONST(val) do {                                                        \
    if (node_create_num(tree, diffed_node, (val)) == TREE_ERROR)                \
    {                                                                           \
        node_destroy(tree, diffed_node);                                        \
        return DIF_ERROR;                                                       \
    }                                                                           \
} while(0)

#define _SUB_CONST(val, slot) do {                                              \
    if (node_create_num(tree, (slot), (val)) == TREE_ERROR)                     \
    {                                                                           \
        node_destroy(tree, diffed_node);                                        \
        return DIF_ERROR;                                                       \
    }                                                                           \
} while(0)

#define _DL(slot) do {                                                          \
    if (dif_nodes(tree, L(node), (slot)) == DIF_ERROR)                          \
    {                                                                           \
        node_destroy(tree, diffed_node);                                        \
        return DIF_ERROR;                                                       \
    }                                                                           \
} while(0)

#define _DR(slot) do {                                                          \
    if (dif_nodes(tree, R(node), (slot)) == DIF_ERROR)                          \
    {                                                                           \
        node_destroy(tree, diffed_node);                                        \
        return DIF_ERROR;                                                       \
    }                                                                           \
} while(0)

#define _CL(slot) do {                                                          \
    if (copy_node(tree, L(node), (slot)) == DIF_ERROR)                          \
    {                                                                           \
        node_destroy(tree, diffed_node);                                        \
        return DIF_ERROR;                                                       \
    }                                                                           \
} while(0)

#define _CR(slot) do {                                                          \
    if (copy_node(tree, R(node), (slot)) == DIF_ERROR)                          \
    {                                                                           \
        node_destroy(tree, diffed_node);                                        \
        return DIF_ERROR;                                                       \
    }                                                                           \
} while(0)

#define _CN(slot) do {                                                          \
    if (copy_node(tree, node, (slot)) == DIF_ERROR)                             \
    {                                                                           \
        node_destroy(tree, diffed_node);                                        \
        return DIF_ERROR;                                                       \
    }                                                                           \
} while(0)

#endif