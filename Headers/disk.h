#ifndef DISK_H
#define DISK_H

#include <stdio.h>

#include "utils.h"
#include "tree.h"

enum is_nil {
    NOT_NIL = 0,
    IS_NIL  = 1
};

Tree_t*     Create_Tree_from_disk     (const char* input_file_name);

Disk_t*     Create_tree_buf_from_disk (FILE* input_file);

TreeNode_t* Get_General  (char** str);
TreeNode_t* Get_Equation (char** str);
TreeNode_t* Get_Term     (char** str);
TreeNode_t* Get_Power    (char** str);
TreeNode_t* Get_Primary  (char** str);
TreeNode_t* Get_Unary    (char** str, char* oper_str);
TreeNode_t* Get_Variable (char** str, char* var_str);
TreeNode_t* Get_Number   (char** str, char* num_str);

Operators   Identify_Oper(char* str);

#endif