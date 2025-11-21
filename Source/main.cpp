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

    Const_Folding_OPT(ROOT(tree_from_disk));
    ONDEBUG( Graphic_Dump_Tree(ROOT(tree_from_disk), "Tree after constant volding"); )

    // printf("Calculate_Tree output: %lg\n", Calculate_Tree(ROOT(tree_from_disk)));

    Tree_t* dif_tree = Create_Derivated_Tree(tree_from_disk);
    Graphic_Dump_Tree( ROOT(dif_tree), "Derivated tree");
    Dump_Tree_to_LaTeX( ROOT(dif_tree) );

    Const_Folding_OPT(ROOT(dif_tree));
    ONDEBUG( Graphic_Dump_Tree(ROOT(dif_tree), "Dif tree after constant volding"); )

    Tree_Dtor(dif_tree);
    Tree_Dtor(tree_from_disk);

    atexit(Logfile_close);
    return 0;
}

