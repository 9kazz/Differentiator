#ifndef TAYLOR_H
#define TAYLOR_H

#include <stdio.h>

#include "Logfile.h"
#include "types.h"

TreeNode_t* Higher_Order_Deriv(TreeNode_t* node, const char* var, int order);
int         Factorial(int num);

#endif