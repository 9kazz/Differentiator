#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "types.h"
#include "tree.h"
#include "utils.h"
#include "verify.h"

Tree_t* Tree_Ctor(TreeNode_t* root) {
    
    SAFE_CALLOC(tree, 1, Tree_t)

    ROOT(tree) = root;
    DISK(tree) = NULL;
    
    ONDEBUG( DUMP_AFTER(tree) )

    return tree;
}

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

TreeNode_t* Node_Ctor(Data_Type type, TreeElem_t data, TreeNode_t* left_son, TreeNode_t* right_son) {

    SAFE_CALLOC(node, 1, TreeNode_t)

    switch (type)
    {
    case TYPE_NUM:
        D_NUM(node) = data.num;  
        break;
        
    case TYPE_OPER:
        D_OPER(node) = data.oper;  
        break;

    case TYPE_VAR:
        D_VAR(node) = data.var;

    default:
        memset( &DATA(node), 0, sizeof(DATA(node)) );
        break;
    }
    
    TYPE(node)   = type;

    LEFT(node)   = left_son;
    RIGHT(node)  = right_son;
    PARENT(node) = NULL;

    return node;
}

TreeNode_t* Node_Ctor_empty(void) {

    SAFE_CALLOC(node, 1, TreeNode_t)

    TYPE(node)   = TYPE_UNKNOWM; 

    LEFT(node)   = NULL;
    RIGHT(node)  = NULL;
    PARENT(node) = NULL;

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

TreeNode_t* Node_Copy(TreeNode_t* node) {
    assert(node);

    TreeNode_t* new_node = Node_Ctor( TYPE(node), DATA(node), LEFT(node), RIGHT(node));
    PARENT(new_node) = PARENT(node);

    return new_node;
}

int Is_Leaf_Node(TreeNode_t* node) {
    assert(node);

    if (LEFT(node)  == NULL && 
        RIGHT(node) == NULL )
    return IS_LEAF;

    return NOT_LEAF;
}