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

TreeErr_t Create_Func_Plot(TreeNode_t* tree_root, double domain_min, double domain_max) {
    assert(tree_root);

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

    SAFE_FOPEN(plot_data, "dump_files\\plot_data.txt", "w");

    for (double cur_x = domain_min, cur_y = 0; cur_x <= domain_max; cur_x += STEP) {
        fprintf(plot_data, "%d\t", cur_x);

        cur_y = Calculate_Tree()
    }

    fclose(plot_data);

}
