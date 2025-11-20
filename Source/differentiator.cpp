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

#define CTOR_ADD(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_ADD}, left_son, right_son)
#define CTOR_MUL(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_MUL}, left_son, right_son)
#define dif_L                          Derivation_func( LEFT(node)  )
#define dif_R                          Derivation_func( RIGHT(node) )
#define cpy_L                          Node_Copy( LEFT(node)  )
#define cpy_R                          Node_Copy( RIGHT(node) )

Tree_t* Create_Derivated_Tree(Tree_t* tree) {
    assert(tree);

    return Tree_Ctor( Derivation_func(ROOT(tree)) );
}

TreeNode_t* Derivation_func(TreeNode_t* node) {
    assert(node);

    if ( TYPE(node) != TYPE_OPER)
        return Elementory_Derivate(node);

    else 
       return Derivate_Operator(node);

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
    case OP_ADD: case OP_SUB:
        return Sum_Sub_Derivate(node);
    
    case OP_MUL:
        return Mul_Derivate(node);

    default:
        return NULL;
    }

    return NULL;
}

TreeNode_t* Sum_Sub_Derivate(TreeNode_t* node) {
    assert(node);

    TreeNode_t* dif_node = NULL;

    TreeNode_t* node_left  = Derivation_func( LEFT(node)  );
    TreeNode_t* node_right = Derivation_func( RIGHT(node) );

    if ( D_OPER(node) == OP_ADD )
        dif_node = Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_ADD}, node_left, node_right);

    else if ( D_OPER(node) == OP_SUB )
        dif_node = Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_SUB}, node_left, node_right);

    return dif_node;
}



TreeNode_t* Mul_Derivate(TreeNode_t* node) {
    assert(node);

    

    TreeNode_t* dif_node = CTOR_ADD( CTOR_MUL(dif_L, cpy_R), CTOR_MUL(cpy_L, dif_R) );


    return dif_node;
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

#undef CTOR_ADD
#undef CTOR_MUL
#undef cpy_L
#undef cpy_R
#undef dif_L
#undef dif_R