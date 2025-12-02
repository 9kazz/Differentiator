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
#include "optimization.h"

#define CTOR_ADD(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_ADD}, left_son, right_son)
#define CTOR_SUB(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_SUB}, left_son, right_son)
#define CTOR_MUL(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_MUL}, left_son, right_son)
#define CTOR_DIV(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_DIV}, left_son, right_son)
#define CTOR_POW(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_POW}, left_son, right_son)
#define CTOR_SQRT(left_son)            Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_SQRT}, left_son, NULL)
#define CTOR_SIN(left_son)             Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_SIN}, left_son, NULL)
#define CTOR_COS(left_son)             Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_COS}, left_son, NULL)
#define CTOR_SINH(left_son)            Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_SINH}, left_son, NULL)
#define CTOR_COSH(left_son)            Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_COSH}, left_son, NULL)
#define CTOR_LN(left_son)              Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_LN}, left_son, NULL)    
#define CTOR_EXP(left_son)             Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_EXP}, left_son, NULL)
#define dif_L                          Derivation_func( LEFT(node),  var, mode )
#define dif_R                          Derivation_func( RIGHT(node), var, mode )
#define cpy_L                          Node_Copy( LEFT(node)  )
#define cpy_R                          Node_Copy( RIGHT(node) )
#define _neg_(expression)              CTOR_MUL( Node_Ctor(TYPE_NUM, (NodeData_t) {.num = -1}, NULL, NULL),  expression)           
#define CTOR_CONST(number)             Node_Ctor(TYPE_NUM,  (NodeData_t) {.num = number}, NULL, NULL)

Tree_t* Create_Derivated_Tree(Tree_t* tree, const char* var, Print_mode mode) {
    assert(tree);

    TreeNode_t* tree_root = ROOT(tree);

    TreeNode_t* new_root  = Derivation_func(tree_root, var, mode);
  
    return Tree_Ctor(new_root);
}

TreeNode_t* Derivation_func(TreeNode_t* node, const char* var, Print_mode mode) {
    assert(node);

    TreeNode_t* new_node      = Optimization_Func(node);
    TreeNode_t* returned_node = new_node;

    if ( TYPE(node) == TYPE_UNKNOWN) 
    {
        fprintf(stderr, "Derivation_func: unknown type\n");
        return NULL;
    }

    else if ( TYPE(node) != TYPE_OPER)
        returned_node = Elementory_Derivate(new_node, var, mode);

    else if ( TYPE(node) == TYPE_OPER) 
        returned_node = Derivate_Operator(new_node, var, mode);
    
    returned_node = Optimization_Func(returned_node);

    if (mode == PRINT) {
        Graphic_Dump_Tree(returned_node, "Derivation process");
        Dump_Dif_Process_to_LaTeX(node, returned_node, var);    
    }
    
    return returned_node;
}

TreeNode_t* Derivate_Operator(TreeNode_t* node, const char* var, Print_mode mode) {
    assert(node);

    if ( TYPE(node) != TYPE_OPER ) {
        fprintf(stderr, "Derivate_Operetor: input data type is not operator\n");
        return NULL;
    }

    switch ( D_OPER(node) )
    {
    case OP_ADD: case OP_SUB: case OP_MUL: case OP_DIV: case OP_SQRT:
        return Arifmetic_Derivate(node, var, mode);

    case OP_SIN: case OP_COS: case OP_TAN: case OP_COT:
        return Trigonometric_Derivate(node, var, mode);

    case OP_ASIN: case OP_ACOS: case OP_ATAN: case OP_ACOT:
        return Arc_trigonometric_Derivate(node, var, mode);

    case OP_SINH: case OP_COSH: case OP_TANH: case OP_COTH: 
        return Hyperbolic_Derivate(node, var, mode);

    case OP_POW:
        return Power_Derivate(node, var, mode);

    case OP_LN: case OP_LOG:
        return Logarithmic_Derivate(node, var, mode);

    case OP_EXP:
        return Exponent_Derivate(node, var, mode);

    default:
        break;
    }

    fprintf(stderr, "Derivate_Operator: unknown operator (%d)\n", D_OPER(node));
    return NULL;
}

TreeNode_t* Arifmetic_Derivate(TreeNode_t* node, const char* var, Print_mode mode) {
    assert(node);
    assert(var);

    switch ( D_OPER(node) )
    {
    case OP_ADD:
        return CTOR_ADD(dif_L, dif_R);

    case OP_SUB:
        return CTOR_SUB(dif_L, dif_R);

    case OP_MUL:
        return CTOR_ADD( CTOR_MUL(dif_L, cpy_R), CTOR_MUL(cpy_L, dif_R) );
        
    case OP_DIV:
        return CTOR_DIV( CTOR_SUB( CTOR_MUL(dif_L, cpy_R), 
                                   CTOR_MUL(cpy_L, dif_R) ),
                         CTOR_MUL(cpy_R, cpy_R) );
    
    case OP_SQRT:
        return CTOR_DIV( dif_L,
                         CTOR_MUL( CTOR_CONST(2),
                                   CTOR_SQRT(cpy_L) ) );
    default:
        break;
    }

    fprintf(stderr, "Arifmetic_Derivate: incorrect operator. Function need to get only arifmetic operators\n");
    return NULL;
}

TreeNode_t* Power_Derivate(TreeNode_t* node, const char* var, Print_mode mode) {
    assert(node);

    if ( D_OPER(node) != OP_POW) {
        fprintf(stderr, "Power_Derivation: node is not power operation\n");
        return NULL;
    }

    if ( TYPE( LEFT(node) ) == TYPE_NUM && TYPE( RIGHT(node) ) == TYPE_NUM )
        return CTOR_CONST(0);

    else if ( TYPE( LEFT(node) ) != TYPE_NUM && TYPE( RIGHT(node) ) == TYPE_NUM )
        return CTOR_MUL( CTOR_MUL(  cpy_R,
                                    CTOR_POW( cpy_L, 
                                             CTOR_SUB( cpy_R, 
                                                       CTOR_CONST(1)) ) ),
                         dif_L );

    else if ( TYPE( LEFT(node) ) == TYPE_NUM && TYPE( RIGHT(node) ) != TYPE_NUM )
        return CTOR_MUL( CTOR_MUL( CTOR_LN(cpy_L), 
                                   CTOR_POW( cpy_L,
                                             cpy_R) ),
                         dif_R );

    else
        return CTOR_MUL( CTOR_EXP( CTOR_MUL( CTOR_LN(cpy_L),
                                             cpy_R ) ),
                         CTOR_ADD( CTOR_MUL( CTOR_DIV( cpy_R, cpy_L),
                                             dif_L),
                                   CTOR_MUL( CTOR_LN(cpy_L), 
                                             dif_R) ) );
                                    
    fprintf(stderr, "Power_Derivate: incorrect arguments of operation\n");
    return NULL;
}

TreeNode_t* Trigonometric_Derivate(TreeNode_t* node, const char* var, Print_mode mode) {
    assert(node);

    switch ( D_OPER(node) )
    {
    case OP_SIN:
        return CTOR_MUL( CTOR_COS(cpy_L), dif_L);

    case OP_COS:
        return CTOR_MUL( _neg_( CTOR_SIN(cpy_L) ), dif_L);

    case OP_TAN:
        return CTOR_DIV( dif_L,
                         CTOR_POW( CTOR_COS(cpy_L), 
                                   CTOR_CONST(2) ) );

    case OP_COT: 
        return _neg_( CTOR_DIV( dif_L,
                                CTOR_POW( CTOR_SIN(cpy_L), 
                                          CTOR_CONST(2) ) ) );

    default:
        break;
    }

    fprintf(stderr, "Trigonometric_Derivate: incorrect operator. Function need to get only trigonometric operators\n");
    return NULL;
}

TreeNode_t* Arc_trigonometric_Derivate(TreeNode_t* node, const char* var, Print_mode mode) {
    assert(node);

    switch ( D_OPER(node) )
    {
    case OP_ASIN:
        return CTOR_DIV( dif_L,
                         CTOR_SQRT( CTOR_SUB( CTOR_CONST(1),
                                              CTOR_POW( cpy_L,
                                                        CTOR_CONST(2) ) ) ) );

    case OP_ACOS:
        return _neg_( CTOR_DIV( dif_L,
                                CTOR_SQRT( CTOR_SUB( CTOR_CONST(1),
                                                     CTOR_POW( cpy_L,
                                                               CTOR_CONST(2) ) ) ) ) );

    case OP_ATAN:
        return CTOR_DIV( dif_L,
                         CTOR_ADD( CTOR_CONST(1),
                                   CTOR_POW( cpy_L,
                                             CTOR_CONST(2) ) ) );


    case OP_ACOT: 
        return _neg_( CTOR_DIV( dif_L,
                                CTOR_ADD( CTOR_CONST(1),
                                          CTOR_POW( cpy_L,
                                                    CTOR_CONST(2) ) ) ) );

    default:
        break;
    }

    fprintf(stderr, "Arc_trigonometric_Derivate: incorrect operator. Function need to get only inverse trigonometric operators\n");
    return NULL;
}

TreeNode_t* Hyperbolic_Derivate(TreeNode_t* node, const char* var, Print_mode mode) {
    assert(node);

    switch ( D_OPER(node) )
    {
    case OP_SINH:
        return CTOR_MUL( CTOR_COSH(cpy_L), dif_L);

    case OP_COSH:
        return CTOR_MUL( ( CTOR_SINH(cpy_L) ), dif_L);

    case OP_TANH:
        return CTOR_DIV( dif_L,
                         CTOR_POW( CTOR_COSH(cpy_L), 
                                   CTOR_CONST(2) ) );

    case OP_COTH: 
        return _neg_( CTOR_DIV( dif_L,
                                CTOR_POW( CTOR_SINH(cpy_L), 
                                          CTOR_CONST(2) ) ) );

    default:
        break;
    }

    fprintf(stderr, "Hyperbolic_Derivate: incorrect operator. Function need to get only hyperbolic operators\n");
    return NULL;
}

TreeNode_t* Logarithmic_Derivate(TreeNode_t* node, const char* var, Print_mode mode) {
    assert(node);

    if ( TYPE( LEFT(node) ) == TYPE_NUM && TYPE( RIGHT(node) ) == TYPE_NUM)
        return CTOR_CONST(0);

    switch ( D_OPER(node) )
    {
    case OP_LN:
        return CTOR_MUL( CTOR_DIV( CTOR_CONST(1), cpy_L ),
                         dif_L );
        
    case OP_LOG:
        return CTOR_DIV( dif_L, 
                         CTOR_MUL( CTOR_LN(cpy_R),
                                   cpy_L ) );

    default:
        break;
    }

    fprintf(stderr, "Logarithmic_Derivate: incorrect operator. Function need to get only logarithmic operators\n");
    return NULL;
}

TreeNode_t* Exponent_Derivate(TreeNode_t* node, const char* var, Print_mode mode) {
    assert(node);

    if ( D_OPER(node) != OP_EXP) {
        fprintf(stderr, "Exponent_Derivate: node is not exponential operation\n");
        return NULL;
    }

    if ( TYPE(node) == TYPE_NUM )
        return CTOR_CONST(0);

    else
        return CTOR_MUL( CTOR_EXP(cpy_L), 
                         dif_L );

    fprintf(stderr, "Exponent_Derivate: incorrect operator. Function need to get only exponential operators\n");
    return NULL;
}

TreeNode_t* Elementory_Derivate(TreeNode_t* node, const char* var, Print_mode mode) {
    assert(node);

    if ( TYPE(node) == TYPE_OPER) {
        fprintf(stderr, "Elementory_Derivate: input data type is operator\n");
        return NULL;
    }

    NodeData_t dif_node_data; 
    memset(&dif_node_data, 0, sizeof(dif_node_data));

    if (TYPE(node) == TYPE_VAR  &&  strcmp( D_VAR_NAME(node), var ) == 0) 
        dif_node_data.num = 1;

    else
        dif_node_data.num = 0;

    return Node_Ctor(TYPE_NUM, dif_node_data, NULL, NULL);
}

double Calculate_Tree(TreeNode_t* node, const char* var, double point) {
    assert(node);

    if ( XOR(var == NULL, isnan(point)) ) {
        fprintf(stderr, "Calculate_tree: NULL pointer to var or point\n");
        return NAN;
    }

    double num_1 = 0;
    double num_2 = 0;

    if ( TYPE(node) == TYPE_NUM) {
        return D_NUM(node);

    } else if ( TYPE(node) == TYPE_OPER) {
        num_1 = Calculate_Tree(LEFT(node), var, point);

        if ( RIGHT(node) )
            num_2 = Calculate_Tree(RIGHT(node), var, point);

        return Calculate_Oper( D_OPER(node), num_1, num_2);

    } else if (TYPE(node) == TYPE_VAR && var == NULL && isnan(point)) {
        return D_VAR_VAL(node);
        
    } else if (TYPE(node) == TYPE_VAR && strcmp(D_VAR_NAME(node), var) == 0 ) {
        return point;

    } else if ( TYPE(node) == TYPE_VAR) {
        return D_VAR_VAL(node);
    }

    fprintf(stderr, "Calculate_tree: unknown type\n");
    return NAN;
}

double Calculate_Oper(Operators oper, double num_1, double num_2) {

    switch (oper)
    {
    case OP_ADD:   return num_1 + num_2;
    case OP_SUB:   return num_1 - num_2;
    case OP_MUL:   return num_1 * num_2;
    case OP_DIV:   return num_1 / num_2;
    case OP_LOG:   return log(num_1) / log(num_2);
    case OP_POW:   return pow(num_1, num_2);
    case OP_SQRT:  return sqrt(num_1);
    case OP_SIN:   return sin(num_1);
    case OP_COS:   return cos(num_1);
    case OP_TAN:   return tan(num_1);
    case OP_COT:   return 1 / tan(num_1);
    case OP_ASIN:  return asin(num_1);
    case OP_ACOS:  return acos(num_1);
    case OP_ATAN:  return atan(num_1);
    case OP_ACOT:  return M_PI / 2 - atan(num_1);
    case OP_SINH:  return sinh(num_1);
    case OP_COSH:  return cosh(num_1);
    case OP_TANH:  return tanh(num_1);
    case OP_COTH:  return -1 / tanh(num_1);
    case OP_EXP:   return exp(num_1);
    case OP_LN:    return log(num_1);

    default:
        fprintf(stderr, "Calculate_Oper: unknown operator\n");
        break;
    }

    return NAN;
}

#undef CTOR_ADD
#undef CTOR_SUB
#undef CTOR_MUL
#undef CTOR_DIV
#undef CTOR_POW
#undef CTOR_SIN
#undef CTOR_COS
#undef CTOR_LN
#undef CTOR_EXP
#undef cpy_L
#undef cpy_R
#undef dif_L
#undef dif_R
#undef _neg_
#undef CTOR_CONST