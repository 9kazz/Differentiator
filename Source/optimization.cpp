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

#define CTOR_CONST(number)       Node_Ctor(TYPE_NUM, (NodeData_t) {.num = number}, NULL, NULL)
#define TYPE_IS_NUM(side)        ( TYPE(side(node))  == TYPE_NUM) ? 1 : 0
#define IS_VALUE_EQ(side, num)   ( TYPE_IS_NUM(side) && D_NUM(side(node)) == num) ? 1 : 0

#define CTOR_FOLDED_NODE(value)     \
        TYPE(node)  = TYPE_NUM;     \
        D_NUM(node) = value;        \
        LEFT(node)  = NULL;         \
        RIGHT(node) = NULL;  

TreeNode_t* Const_Folding_OPT(TreeNode_t* node) {
    assert(node);

    double new_num = 0;

    if ( LEFT(node) )
        Const_Folding_OPT( LEFT(node) );
    
    if ( RIGHT(node) )
        Const_Folding_OPT( RIGHT(node) );

    if ( Is_Leaf_Node(node) )       return NULL;
    if ( TYPE(node) != TYPE_OPER )  return NULL;

    if ( Is_unary_oper(D_OPER(node)) && TYPE_IS_NUM(LEFT) )
    {
        new_num = Calculate_Tree(node);

        Node_Dtor( LEFT(node) );
        
        CTOR_FOLDED_NODE(new_num)
    }

    else if ( ! Is_unary_oper(D_OPER(node)) && TYPE_IS_NUM(LEFT) 
                                            && TYPE_IS_NUM(RIGHT) )
    {
        new_num = Calculate_Tree(node);

        Node_Dtor( LEFT(node)  );
        Node_Dtor( RIGHT(node) );

        CTOR_FOLDED_NODE(new_num)
    }

    // ONDEBUG( Graphic_Dump_Tree(node, "Tree after constant volding"); )
    return node;
}

// TreeNode_t* Del_Neutral_Elem_OPT(TreeNode_t* node) {
//     assert(node);

//     double new_num = 0;

//     if ( LEFT(node) )
//         Del_Neutral_Elem_OPT( LEFT(node) );
    
//     if ( RIGHT(node) )
//         Del_Neutral_Elem_OPT( RIGHT(node) );

//     if ( Is_Leaf_Node(node) )       return NULL;
//     if ( TYPE(node) != TYPE_OPER )  return NULL;

//     switch ( D_OPER(node) )
//     {
//     case OP_ADD:
//         if ( IS_VALUE_EQ(LEFT, 0) ) 
//         {
//             if ( PARENT(node) ) 
//             {
                
//             }

            
//         }

        
//         break;
    
//     default:
//         break;
//     }
// }

// TreeNode_t* Delete_Useless_Oper_Node(TreeNode_t* node, NodeSon useful_side) {
//     assert(node);

//     if ( PARENT(node) )
//     {
//         if ( LEFT(PARENT(node)) == node )
//         {
//             if (useful_side == SON_L)
//             {
//                 LEFT(PARENT(node)) = LEFT(node);
//                 PARENT(LEFT(node)) = PARENT(node);
//             }

//             else
//             {
//                 LEFT(PARENT(node)) = RIGHT(node);
//                 PARENT(RIGHT(node)) = PARENT(node);
//             }
//         }

//         else 
//         {
//             if (useful_side == SON_L)
//             {
//                 RIGHT(PARENT(node)) = LEFT(node);
//                 PARENT(LEFT(node)) = PARENT(node);
//             }

//             else
//             {
//                 RIGHT(PARENT(node)) = RIGHT(node);
//                 PARENT(RIGHT(node)) = PARENT(node);
//             }
//         }
//     }

//     else 
//     {

//     }
// }

// #undef CTOR_CONST
// #undef TYPE_IS_NUM
// #undef IS_VALUE_EQ
// #undef CTOR_FOLDED_NODE