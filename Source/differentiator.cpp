#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <math.h>

#include "types.h"
#include "Logfile.h"
#include "disk.h" 
#include "utils.h"
#include "tree.h"
#include "verify.h"
#include "dump.h"
#include "differentiator.h"

Tree_t* Create_Derivated_Tree(Tree_t* tree) {
    assert(tree);

    return Tree_Ctor( Derivation_func(ROOT(tree)) );
}

TreeNode_t* Derivation_func(TreeNode_t* node) {
    assert(node);

    if ( TYPE(node) != TYPE_OPER)
    {
        return Elementory_Derivate(node);
    }

    else 
    {
       return Derivate_Operator(node);
    }

    fprintf(stderr, "Derivation_func: unknown type\n");
    return NULL;
}

TreeNode_t* Derivate_Operator(TreeNode_t* node) {
    assert(node);

    if ( TYPE(node) != TYPE_OPER ) {
        fprintf(stderr, "Derivate_Operetor: input data type is not operator\n");
        return NULL;
    }

    switch ( D_OPER(node) )
    {
    case OP_ADD:
        return Sum_Derivate(node);
    
    default:
        return NULL;
    }

    return NULL;
}

TreeNode_t* Sum_Derivate(TreeNode_t* node) {
    assert(node);

    TreeNode_t* node_left  = Derivation_func( LEFT(node)  );
    TreeNode_t* node_right = Derivation_func( RIGHT(node) );

    TreeNode_t* sum_node = Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_ADD}, node_left, node_right);

    PARENT(node_left)  = sum_node;
    PARENT(node_right) = sum_node;

    return sum_node;
}

TreeNode_t* Elementory_Derivate(TreeNode_t* node) {
    assert(node);

    if ( TYPE(node) == TYPE_OPER) {
        fprintf(stderr, "Elementory_Derivate: input data type is operator\n");
        return NULL;
    }

    NodeData_t dif_node_data; 
    memset(&dif_node_data, 0, sizeof(dif_node_data));

    if (TYPE(node) == TYPE_VAR  &&  strcmp( D_VAR_NAME(node), "x" ) == 0) 
        dif_node_data.num = 1;

    else
        dif_node_data.num = 0;

    return Node_Ctor(TYPE_NUM, dif_node_data, NULL, NULL);
}

double Calculate_Tree(TreeNode_t* node) {
    assert(node);

    double num_1 = 0;
    double num_2 = 0;

    if ( TYPE(node) == TYPE_NUM) {
        return D_NUM(node);

    } else if ( TYPE(node) == TYPE_VAR) {
        return D_VAR_VAL(node);

    } else if ( TYPE(node) == TYPE_OPER) {
        num_1 = Calculate_Tree( LEFT(node) );
        if ( RIGHT(node) )
            num_2 = Calculate_Tree( RIGHT(node) );

        switch ( D_OPER(node) )
        {
        case OP_ADD:
            return num_1 + num_2;
        
        case OP_SUB:
            return num_1 - num_2;

        case OP_MUL:
            return num_1 * num_2;

        case OP_DIV:
            return num_1 / num_2;

        default:
            fprintf(stderr, "Calculate_tree: unknown operator\n");
            break;
        }
    }
    
    fprintf(stderr, "Calculate_tree: unknown type\n");
    return NAN;
}

