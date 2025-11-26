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
#include "taylor.h"

FILE* Logfile = fopen("Logfile.htm", "w");
FILE* Tex_Log = fopen("LaTeX.tex",   "w");

void Logfile_close(void) {
    fclose(Logfile);
    fclose(Tex_Log);
}

int main() {
    assert(Logfile);

    Tree_t* tree_from_disk = Create_Tree_from_disk("disk_input.txt");
    Graphic_Dump_Tree( ROOT(tree_from_disk) , "Tree created from disk: " __FILE__);

    ROOT(tree_from_disk) = Optimization_Func(ROOT(tree_from_disk));
    ONDEBUG( Graphic_Dump_Tree(ROOT(tree_from_disk), "Tree after optimization"); )

    Tree_t* dif_tree = Create_Derivated_Tree_Doc(tree_from_disk, "x", 7);

    // TreeNode_t* n_dif_tree = Higher_Order_Deriv(ROOT(tree_from_disk), "x", 2);
    // Graphic_Dump_Tree(n_dif_tree, "Tree after N deriv");
    // Node_Dtor(n_dif_tree);

    // TreeNode_t* taylor_tree = Taylor_Series_Expansion( ROOT(tree_from_disk), "x", "x0", 2);
    // ONDEBUG( Graphic_Dump_Tree(taylor_tree, "Taylor"); )

    Tree_Dtor(dif_tree);
    // Node_Dtor(taylor_tree);
    Tree_Dtor(tree_from_disk);

    // system("gnuplot -e \""
    //    "set terminal png;"
    //    "set output 'dump_files/plot_image.png';"
    //    "plot 'dump_files/plot_data.txt' with lines title 'sin(x)';"
    //    "\"");

    atexit(Logfile_close);
    return 0;
}

