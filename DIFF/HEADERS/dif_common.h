#ifndef DIF_COMMON_H
#define DIF_COMMON_H

#include <stdio.h>
#include <math.h>
#include "../../BIN_TREE/HEADERS/Tree_Common.h"
#include "../../BIN_TREE/HEADERS/Tree_Init_Ops.h"

enum dif_error_t   
{ DIF_SUCCESS = 0, 
    DIF_ERROR = 1 
};

enum dif_error_codes
{
    DIF_OK              = 0,
    DIF_NODE_NOT_CREATE = 1<<17,
    DIF_SIMPLIFY_FAIL   = 1<<18
};

extern dif_error_t (*dif_comands[])(tree_t*, node_t*, node_t**, const char*, FILE*);

#endif