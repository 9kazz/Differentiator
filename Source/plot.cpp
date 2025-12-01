#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "types.h"
#include "Logfile.h"
#include "disk.h" 
#include "utils.h"
#include "tree.h"
#include "verify.h"
#include "dump.h"
#include "differentiator.h"
#include "optimization.h"
#include "plot.h"

TreeErr_t Create_Plot_Func_and_Deriv(TreeNode_t* tree_root, TreeNode_t* deriv_tree_root, TreeNode_t* Taylor_tree_root,
                                     const char* var,       
                                     double point, double range)
{
    assert(deriv_tree_root);
    assert(tree_root);
    assert(var);

    SAFE_FOPEN(plot_data, "dump_files/plot_data.txt", "w");

    double func_in_point  = Calculate_Tree(tree_root, var, point);
    double tanget_point_1 = func_in_point + range * Calculate_Tree(deriv_tree_root, var, point);
    double tanget_point_2 = func_in_point - range * Calculate_Tree(deriv_tree_root, var, point);

    fprintf(plot_data, "# f(%s)\n", var);
    Create_Func_Plot_Data(plot_data, tree_root, var, point, range);
    
    fprintf(plot_data, "\n\n");

    fprintf(plot_data, "# df/d%s\n", var);
    Create_Func_Plot_Data(plot_data, deriv_tree_root, var, point, range);    

    fprintf(plot_data, "\n\n");

    fprintf(plot_data, "# P(%s)\n", var);
    Create_Func_Plot_Data(plot_data, Taylor_tree_root, var, point, range);    

    fprintf(plot_data, "\n\n");

    fprintf(plot_data, "# Central point(%lg, %lg)\n", point, func_in_point);
    fprintf(plot_data, "%lg\t%lg\n", point, func_in_point);

    fprintf(plot_data, "\n\n");

    fprintf(plot_data, "# Tanget \n");
    fprintf(plot_data, "%lg\t%lg\n", point + range, tanget_point_1);
    fprintf(plot_data, "%lg\t%lg\n", point - range, tanget_point_2);

    fclose(plot_data);

    system("gnuplot -e \""
        "set terminal png;"
        "set output 'dump_files/plot_image.png';"
        "set title 'Функция и ее производная';"
        "set xlabel 'X';"
        "set ylabel 'Y';"
        "set grid;"
        "plot 'dump_files/plot_data.txt' index 0 with lines linewidth 2 linecolor 'red' title 'f', "
        "     'dump_files/plot_data.txt' index 1 with lines linewidth 2 title 'df/dx', "
        "     'dump_files/plot_data.txt' index 2 with lines linewidth 2 title 'P(x)', "
        "     'dump_files/plot_data.txt' index 3 with points pointtype 7 pointsize 1.5 linecolor 'red' linewidth 1 title 'Central point', "
        "     'dump_files/plot_data.txt' index 4 with lines linewidth 1.5 linecolor 'green' title 'Tanget';"
        "\"");

    return END_WITH_SUC;
}

TreeErr_t Create_Func_Plot_Data(FILE* plot_data, TreeNode_t* tree_root, const char* var, double point, double range) {
    assert(plot_data);
    assert(tree_root);
    assert(var);

    const int    POINT_AMOUNT = 1000;
    const double STEP         = range / (0.5 * POINT_AMOUNT);

    for (double cur_x = point - range, cur_y = 0; cur_x <= point + range; cur_x += STEP) {

        cur_y = Calculate_Tree(tree_root, var, cur_x);

        fprintf(plot_data, "%lg\t%lg\n", cur_x, cur_y);
    }

    return END_WITH_SUC;
}
