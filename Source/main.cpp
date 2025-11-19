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

#define D_OPER(node)    node->data.oper
#define D_NUM(node)     node->data.num
#define D_VAR(node)     node->data.var
#define TYPE(node)      node->type
#define LEFT(node)      node->left
#define RIGHT(node)     node->right
#define ROOT(tree)      tree->root
#define DISK(tree)      tree->disk
#define DISK_BUF(tree)  tree->disk->buffer
#define DISK_SIZE(tree) tree->disk->size

FILE* Logfile = fopen("Logfile.htm", "w");

void Logfile_close(void) {
    fclose(Logfile);
}

int main() {
    assert(Logfile);

    Tree_t* tree_from_disk = Create_Tree_from_disk("disk_input.txt");
    Graphic_Dump_Tree(tree_from_disk, "Tree create from disk: " __FILE__);

    Tree_Dtor(tree_from_disk);

    atexit(Logfile_close);
    return 0;
}

