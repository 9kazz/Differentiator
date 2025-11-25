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

#define CTOR_ADD(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_ADD}, left_son, right_son)
#define CTOR_SUB(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_SUB}, left_son, right_son)
#define CTOR_MUL(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_MUL}, left_son, right_son)
#define CTOR_POW(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_POW}, left_son, right_son)
#define CTOR_CONST(number)             Node_Ctor(TYPE_NUM, (NodeData_t) {.num = number}, NULL, NULL)

// TreeNode_t* One_Series_Term(TreeNode_t* deriv_node) {
//     assert(deriv_node);



// }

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