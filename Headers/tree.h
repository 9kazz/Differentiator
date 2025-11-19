#ifndef TREE_H
#define TREE_H 

#include <stdio.h>



Tree_t*     Tree_Ctor(void);
TreeErr_t   Tree_Dtor(Tree_t* tree);

TreeNode_t* Node_Ctor(TreeElem_t  data);
TreeNode_t* Node_Ctor_empty(void);
TreeErr_t   Node_Dtor(TreeNode_t* node);

int         Is_Leaf_Node(TreeNode_t* node);

TreeNode_t* Find_Node_in_tree (TreeNode_t* node, const char* finding_data);

#endif