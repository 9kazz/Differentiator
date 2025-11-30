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
#include "taylor.h"

#define CTOR_ADD(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_ADD}, left_son, right_son)
#define CTOR_SUB(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_SUB}, left_son, right_son)
#define CTOR_MUL(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_MUL}, left_son, right_son)
#define CTOR_DIV(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_DIV}, left_son, right_son)
#define CTOR_POW(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_POW}, left_son, right_son)
#define CTOR_CONST(number)             Node_Ctor(TYPE_NUM,  (NodeData_t) {.num  = number},  NULL, NULL)
#define CTOR_VAR(var_name)             Node_Ctor(TYPE_VAR,  (NodeData_t) {.var  = Get_Var_Ptr(var_name)},  NULL, NULL)

TreeNode_t* Taylor_Series_Expansion(TreeNode_t* deriv_node, const char* var, double point, int order) {
    assert(deriv_node);
    assert(var);
    assert( ! isnan(point));

    Bools is_neg = FALSE;

    TreeNode_t* new_term    = NULL;
    TreeNode_t* result_tree = CTOR_CONST( Calculate_Tree(deriv_node, var, point) );

    for (int der_num = 1; der_num <= order; der_num++)
    {
        new_term = One_Series_Term(deriv_node, var, point, der_num, &is_neg);

        if (is_neg) {
            result_tree = CTOR_SUB(result_tree, new_term);    
            is_neg = FALSE;
            continue;
        }

        result_tree = CTOR_ADD(result_tree, new_term);
    }

    Bools fake_var = TRUE;
    result_tree    = Del_Neutral_Elem_OPT(result_tree, &fake_var);

    return result_tree;
}

TreeNode_t* One_Series_Term(TreeNode_t* deriv_node, const char* var, double point, int order, Bools* is_neg) {
    assert(deriv_node);
    assert(var);
    assert( ! isnan(point));
    
    TreeNode_t* full_coef = NULL;

    double coef = Taylor_Coef(deriv_node, var, point, order);
    double fact = Factorial  (order);

    if (Double_compare(coef / fact, 0) == LESS) {
        coef *= -1;
        *is_neg = TRUE;
    }
        
    if (is_int(coef / fact)) {
        full_coef = CTOR_CONST(coef / fact);
    } else if (is_int(coef) && is_int(fact)) {
        full_coef = CTOR_DIV( CTOR_CONST(coef), CTOR_CONST(fact) );
    } else {
        full_coef = CTOR_CONST(coef / fact);
    }

    return CTOR_MUL( full_coef, 
                     CTOR_POW( CTOR_SUB( CTOR_VAR(var),
                                         CTOR_CONST(point) ),
                               CTOR_CONST(order) ) );
}

double Taylor_Coef(TreeNode_t* deriv_node, const char* var, double point, int order) {
    assert(deriv_node);
    assert(var);
    assert( ! isnan(point));

    TreeNode_t* dif_tree = Higher_Order_Deriv(deriv_node, var, order);

    double result = Calculate_Tree(dif_tree, var, point);

    Node_Dtor(dif_tree);

    return result;
}

TreeNode_t* Higher_Order_Deriv(TreeNode_t* node, const char* var, int order) {
    assert(node);

    TreeNode_t* result_node = node;
    TreeNode_t* temp        = node;

    for (int dif_order = 0; dif_order < order; dif_order++) {
        temp = result_node;
        result_node = Derivation_func(result_node, var, NOT_PRINT);

        if (temp != node && temp != NULL)
            Node_Dtor(temp);
    }

    return result_node;
}

int Factorial(int num) {

    if (num < 0) {
        fprintf(stderr, "Factorial: input number is negative\n");
        return -1;
    }

    int result = 1;

    for (int cur_iter = 1; cur_iter <= num; cur_iter++) {
        result *= cur_iter;
    }
    
    return result;
}

#undef CTOR_ADD
#undef CTOR_SUB
#undef CTOR_MUL
#undef CTOR_DIV
#undef CTOR_POW
#undef CTOR_CONST
#undef CTOR_VAR