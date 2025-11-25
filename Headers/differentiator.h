#ifndef DIFFERENTIATOR_H
#define DIFFERENTIATOR_H

#include <stdio.h>

#include "types.h"

Tree_t*     Create_Derivated_Tree      (Tree_t* tree);

TreeNode_t* Derivation_func            (TreeNode_t* node);
TreeNode_t* Derivate_Operator          (TreeNode_t* node);

TreeNode_t* Arifmetic_Derivate         (TreeNode_t* node);
TreeNode_t* Power_Derivate             (TreeNode_t* node);
TreeNode_t* Trigonometric_Derivate     (TreeNode_t* node);
TreeNode_t* Arc_trigonometric_Derivate (TreeNode_t* node);
TreeNode_t* Hyperbolic_Derivate        (TreeNode_t* node);
TreeNode_t* Logarithmic_Derivate       (TreeNode_t* node);
TreeNode_t* Exponent_Derivate          (TreeNode_t* node);

TreeNode_t* Elementory_Derivate        (TreeNode_t* node);

double      Calculate_Tree             (TreeNode_t* node);

#endif