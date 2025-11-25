#ifndef DIFFERENTIATOR_H
#define DIFFERENTIATOR_H

#include <stdio.h>

#include "types.h"

Tree_t*     Create_Derivated_Tree      (Tree_t* tree,     const char* var, Print_mode mode);

TreeNode_t* Derivation_func            (TreeNode_t* node, const char* var, Print_mode mode);
TreeNode_t* Derivate_Operator          (TreeNode_t* node, const char* var, Print_mode mode);

TreeNode_t* Arifmetic_Derivate         (TreeNode_t* node, const char* var, Print_mode mode);
TreeNode_t* Power_Derivate             (TreeNode_t* node, const char* var, Print_mode mode);
TreeNode_t* Trigonometric_Derivate     (TreeNode_t* node, const char* var, Print_mode mode);
TreeNode_t* Arc_trigonometric_Derivate (TreeNode_t* node, const char* var, Print_mode mode);
TreeNode_t* Hyperbolic_Derivate        (TreeNode_t* node, const char* var, Print_mode mode);
TreeNode_t* Logarithmic_Derivate       (TreeNode_t* node, const char* var, Print_mode mode);
TreeNode_t* Exponent_Derivate          (TreeNode_t* node, const char* var, Print_mode mode);

TreeNode_t* Elementory_Derivate        (TreeNode_t* node, const char* var, Print_mode mode);

double      Calculate_Tree             (TreeNode_t* node, const char* var, const char* point);
double      Calculate_Oper             (Operators   oper, double num_1,    double num_2);

#endif