#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "types.h"
#include "tree.h"
#include "utils.h"
#include "verify.h"

#define DATA(node)      node->data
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

// Tree_t* Tree_Ctor() {

//     TreeNode_t* root = Node_Ctor("Neizvestno chto");
    
//     SAFE_CALLOC(tree, 1, Tree_t)

//     ROOT(tree) = root;
//     DISK(tree) = NULL;
    
//     ONDEBUG( DUMP_AFTER(tree) )

//     return tree;
// }

TreeErr_t Tree_Dtor(Tree_t* tree) {
    assert(tree);

    // ONDEBUG( DUMP_BEFORE(tree) ) 

    if ( ! tree) {
        fprintf(stderr, "Node_Dtor: NULL-pointer to TreeNode_t\n");
        return EC_NULL_POINTER;
    }

    Node_Dtor(ROOT(tree));

    if ( DISK(tree) ) {
        free(DISK_BUF(tree));
        free(DISK(tree));
    }

    free(tree);

    return END_WITH_SUC;
}

// TreeNode_t* Node_Ctor(TreeElem_t data) {

//     SAFE_CALLOC(node, 1, TreeNode_t)

//     TreeElem_t data_aloc = strdup(data);
    
//     DATA(node)  = data_aloc;

//     LEFT(node)     = NULL;
//     RIGHT(node)    = NULL;

//     return node;
// }

TreeNode_t* Node_Ctor_empty(void) {

    SAFE_CALLOC(node, 1, TreeNode_t)

    TYPE(node)  = UNKNOWM_TYPE; 
    LEFT(node)  = NULL;
    RIGHT(node) = NULL;

    return node;
}

TreeErr_t Node_Dtor(TreeNode_t* node) {
    assert(node);

    if ( ! node) {
        fprintf(stderr, "Node_Dtor: NULL-pointer to TreeNode_t\n");
        return EC_NULL_POINTER;
    }

    if (LEFT(node))
        Node_Dtor(LEFT(node));
    
    if (RIGHT(node))
        Node_Dtor(RIGHT(node));

    free(node);

    return END_WITH_SUC;
}

int Is_Leaf_Node(TreeNode_t* node) {
    assert(node);

    if (LEFT(node)  == NULL && 
        RIGHT(node) == NULL )
    return IS_LEAF;

    return NOT_LEAF;
}

// TreeNode_t* Find_Node_in_tree (TreeNode_t* node, const char* finding_data) {
//     assert(node);
//     assert(finding_data);

//     TreeNode_t* found_node = NULL;

//     if (Is_Leaf_Node(node)) 
//     {
//         if (strcmp( DATA(node), finding_data) == 0) 
//             return node;

//         return NULL;
//     }

//     if ( LEFT(node) ) 
//     {
//         found_node = Find_Node_in_tree( LEFT(node), finding_data);

//         if (found_node != NULL)
//             return found_node;
//     }


//     if ( RIGHT(node) ) 
//     {
//         found_node = Find_Node_in_tree( RIGHT(node), finding_data);

//         if (found_node != NULL)
//             return found_node;
//     }

//     return NULL;
// }