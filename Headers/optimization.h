#ifndef OPTIMIZATION_H
#define OPTIMIZATION_H

#include <stdio.h>

#include "Logfile.h"
#include "types.h"

TreeNode_t* Optimization_Func    (TreeNode_t* node);
TreeNode_t* Const_Folding_OPT    (TreeNode_t* node,  Bools* Tree_was_Changed);
TreeNode_t* Del_Neutral_Elem_OPT (TreeNode_t* node,  Bools* Tree_was_Changed);

TreeNode_t* Del_Useless_Oper     (TreeNode_t* node, NodeSon son, Bools* Tree_was_Changed);

#endif