#include <stdio.h>

enum dif_error_t 
{
    DIF_SUCCESS = 0,
    DIF_ERROR   = 1
};

enum dif_error_codes
{
    DIF_OK                   = 0,
    TREE_INCORRECT_NODE_TYPE = 1<<1,
    DIF_NODE_NOT_CREATE      = 1<<2,
    DIF_INCORRECT_OPER       = 1<<3
};

// DSL -------------------------------------------------

