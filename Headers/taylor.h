#ifndef TAYLOR_H
#define TAYLOR_H

#include <stdio.h>

#include "Logfile.h"
#include "types.h"

TreeNode_t* Taylor_Series_Expansion (TreeNode_t* deriv_node, const char* var, double point, int order);

TreeNode_t* One_Series_Term         (TreeNode_t* deriv_node, const char* var, double point, int order, Bools* is_neg);
double      Taylor_Coef             (TreeNode_t* deriv_node, const char* var, double point, int order);

TreeNode_t* Higher_Order_Deriv      (TreeNode_t* node, const char* var, int order);
int         Factorial               (int num);

#endif