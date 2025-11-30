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

#define CTOR_CONST(number)  Node_Ctor(TYPE_NUM, (NodeData_t) {.num = number}, NULL, NULL)

#define CTOR_FOLDED_NODE(value)      \
        Node_Dtor( LEFT(node)  );    \
        Node_Dtor( RIGHT(node) );    \
        TYPE(node)  = TYPE_NUM;      \
        D_NUM(node) = value;         \
        LEFT(node)  = NULL;          \
        RIGHT(node) = NULL;          \
        *Tree_was_Changed = TRUE;

#define DEL_USELESS_OPER(side)  result_node = Del_Useless_Oper(node, side, Tree_was_Changed);


TreeNode_t* Optimization_Func(TreeNode_t* node) {
    assert(node);

    TreeNode_t* result_node = node;
    Bools Tree_was_Changed = FALSE;

    do {
        Tree_was_Changed = FALSE;

        result_node = Const_Folding_OPT    (result_node, &Tree_was_Changed); 
        result_node = Del_Neutral_Elem_OPT (result_node, &Tree_was_Changed); 
        
    } while (Tree_was_Changed);

    return result_node;
}

TreeNode_t* Const_Folding_OPT(TreeNode_t* node, Bools* Tree_was_Changed) {
    assert(node);
    assert(Tree_was_Changed);

    double new_num = 0;

    if ( LEFT(node) )
        Const_Folding_OPT( LEFT(node), Tree_was_Changed);
    
    if ( RIGHT(node) )
        Const_Folding_OPT( RIGHT(node), Tree_was_Changed);

    if ( Is_Leaf_Node(node) )       return node;
    if ( TYPE(node) != TYPE_OPER )  return node;

    if ( Is_unary_oper(D_OPER(node)) && Is_type_num(node, SON_L) )
    {
        new_num = Calculate_Tree(node, NULL, NAN);
        
        CTOR_FOLDED_NODE(new_num)
    }

    else if ( ! Is_unary_oper(D_OPER(node)) && Is_type_num(node, SON_L) 
                                            && Is_type_num(node, SON_R) )
    {
        new_num = Calculate_Tree(node, NULL, NAN);

        CTOR_FOLDED_NODE(new_num)
    }

    return node;
}

TreeNode_t* Del_Neutral_Elem_OPT(TreeNode_t* node, Bools* Tree_was_Changed) {
    assert(node);
    assert(Tree_was_Changed);
 
    double new_num = 0;
    TreeNode_t* returned_node = node;
    TreeNode_t* result_node   = node;

    if ( Is_Leaf_Node(node) )       return node;
    if ( TYPE(node) != TYPE_OPER )  return node;

    if ( LEFT(node) ) {
        returned_node         = Del_Neutral_Elem_OPT( LEFT(node), Tree_was_Changed);
        LEFT(node)            = returned_node;
        PARENT(returned_node) = node;
    }
    
    if ( RIGHT(node) ) {
        returned_node         = Del_Neutral_Elem_OPT( RIGHT(node), Tree_was_Changed);
        RIGHT(node)           = returned_node;
        PARENT(returned_node) = node;
    }

    switch ( D_OPER(node) )
    {
    case OP_ADD:
        if ( Compare_Son_with_Num(node, SON_L, 0, EQUAL) )  { DEL_USELESS_OPER(SON_L);  return result_node; }
        if ( Compare_Son_with_Num(node, SON_R, 0, EQUAL) )  { DEL_USELESS_OPER(SON_R);  return result_node; }
        break;

    case OP_SUB:
        if ( Compare_Son_with_Num(node, SON_R, 0, EQUAL) )  { DEL_USELESS_OPER(SON_R);  return result_node; }
        break;

    case OP_MUL:
        if ( Compare_Son_with_Num(node, SON_R, 1, EQUAL) )  { DEL_USELESS_OPER(SON_R);  return result_node; }
        if ( Compare_Son_with_Num(node, SON_L, 1, EQUAL) )  { DEL_USELESS_OPER(SON_L);  return result_node; }

        if ( Compare_Son_with_Num(node, SON_R, 0, EQUAL) )  { CTOR_FOLDED_NODE(0);      return result_node; }
        if ( Compare_Son_with_Num(node, SON_L, 0, EQUAL) )  { CTOR_FOLDED_NODE(0);      return result_node; }

        break;

    case OP_DIV:
        if ( Compare_Son_with_Num(node, SON_R, 1, EQUAL) )  { DEL_USELESS_OPER(SON_R);  return result_node; }
        if ( Compare_Son_with_Num(node, SON_L, 0, EQUAL) )  { CTOR_FOLDED_NODE(0);      return result_node; }

        break;

    case OP_POW:
        if ( Compare_Son_with_Num(node, SON_R, 1, EQUAL) )  { DEL_USELESS_OPER(SON_R);  return result_node; }
        if ( Compare_Son_with_Num(node, SON_R, 0, EQUAL) )  { CTOR_FOLDED_NODE(1);      return result_node; }

        if ( Compare_Son_with_Num(node, SON_L, 1, EQUAL) )  { CTOR_FOLDED_NODE(1);      return result_node; }
        if ( Compare_Son_with_Num(node, SON_L, 0, EQUAL) )  { CTOR_FOLDED_NODE(0);      return result_node; }

        break;

    case OP_LOG:
        if ( Compare_Son_with_Num(node, SON_L, 1, EQUAL) )  { CTOR_FOLDED_NODE(0);      return result_node; }
        break;

    default:
        break;
    }

    return result_node;
}

TreeNode_t* Del_Useless_Oper(TreeNode_t* node, NodeSon son, Bools* Tree_was_Changed) {
    assert(node);
    assert(Tree_was_Changed);

    TreeNode_t* result       = NULL;
    TreeNode_t* node_to_del  = NULL;
    TreeNode_t* node_to_safe = NULL;

    if (son == SON_L) {
        node_to_del  = LEFT(node);
        node_to_safe = RIGHT(node);

    } else {
        node_to_del  = LEFT(node);
        node_to_safe = RIGHT(node);
    }

    result = RIGHT(node);
    free( node_to_del );
    PARENT( node_to_safe ) = PARENT(node);
    free(node);
    *Tree_was_Changed = TRUE;

    return result;
}

#undef CTOR_CONST
#undef CTOR_FOLDED_NODE
#undef DEL_USELESS_OPER