#ifndef PLOT_H
#define PLOT_H

#include <stdio.h>

#include "Logfile.h"
#include "types.h"

TreeErr_t Create_Plot_Func_and_Deriv (TreeNode_t* tree_root, TreeNode_t* deriv_tree_root, TreeNode_t* Taylor_tree_root, const char* var, double point, double range_x, double range_y);

TreeErr_t Create_Func_Plot_Data      (FILE* plot_data, TreeNode_t* tree_root, const char* var, double point, double range_x, double range_y);

#endif