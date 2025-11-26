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

TreeErr_t Create_Plot_Func_and_Deriv(TreeNode_t* tree_root, TreeNode_t* deriv_tree_root, 
                                     const char* var,       
                                     double domain_min, double domain_max)
{
    assert(deriv_tree_root);
    assert(tree_root);
    assert(var);

    SAFE_FOPEN(plot_data, "dump_files/plot_data.txt", "w");

    fprintf(plot_data, "# f(%s)\n", var);
    Create_Func_Plot_Data(plot_data, tree_root, var, domain_min, domain_max);
    
    fprintf(plot_data, "\n\n");

    fprintf(plot_data, "# f`(%s)\n", var);
    Create_Func_Plot_Data(plot_data, deriv_tree_root, var, domain_min, domain_max);    

    fclose(plot_data);

    system("gnuplot -e \""
        "set terminal png;"
        "set output 'dump_files/plot_image.png';"
        "set title 'Функция и ее производная';"
        "set xlabel 'X';"
        "set ylabel 'Y';"
        "set grid;"
        "plot 'dump_files/plot_data.txt' index 0 with lines title 'f', 'dump_files/plot_data.txt' index 1 with lines title 'df/dx';"
        "\"");

    return END_WITH_SUC;
}

TreeErr_t Create_Func_Plot_Data(FILE* plot_data, TreeNode_t* tree_root, const char* var, double domain_min, double domain_max) {
    assert(plot_data);
    assert(tree_root);
    assert(var);

    if ( Double_compare(domain_min, domain_max) == EQUAL ) {
        fprintf(stderr, "Create_Func_Plot: incorrect domain value: domain_min = domain_max\n");
        return END_WITH_ERR;
    }

    if ( Double_compare(domain_min, domain_max) == MORE ) {
        fprintf(stderr, "Create_Func_Plot: incorrect domain value: domain_min > domain_max\n");
        double temp = domain_max;
        domain_max  = domain_min;
        domain_min  = temp;
    }

    const int    POINT_AMOUNT = 1000;
    const double STEP         = (domain_max - domain_min) / POINT_AMOUNT;

    for (double cur_x = domain_min, cur_y = 0; cur_x <= domain_max; cur_x += STEP) {

        cur_y = Calculate_Tree(tree_root, var, cur_x);

        fprintf(plot_data, "%lg\t%lg\n", cur_x, cur_y);
    }

    return END_WITH_SUC;
}
