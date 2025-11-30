#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>

const int POISON = 0xDEADFACE;

enum util_constants {
    END_WITH_SUC = 1
};

int       skip_space           (char* buffer, size_t size_of_buf, size_t cur_idx);
ArgsCount Is_unary_oper        (Operators oper_code);
Bools     Compare_Son_with_Num (TreeNode_t* node, NodeSon son, double value, Compare relation);
Bools     Is_type_num          (TreeNode_t* node, NodeSon son);
Compare   Double_compare       (double num_1, double num_2);
double    Set_Var_Value        (const char* var_name, double new_value);
double    Get_Var_Value        (const char* var_name);
VarArr_t* Get_Var_Ptr          (const char* var_name);
double    make_double          (int decim, int fract);
int       is_int               (double num);

#define SAFE_CALLOC(name, size_of_buf, el_type)                                                             \
    el_type* temp_##name = (el_type*) calloc(size_of_buf, sizeof(el_type));                                 \
                                                                                                            \
    if (temp_##name == NULL)                                                                                \
        fprintf(stderr, "Allocation error of " #name " in %s (%s:%d)\n", __func__, __FILE__, __LINE__);     \
                                                                                                            \
    el_type* name = temp_##name;    
    
#define SAFE_FOPEN(name, file, mode)                                                                        \
    FILE* temp_##name = fopen(file, mode);                                                                  \
                                                                                                            \
    if (temp_##name == NULL)                                                                                \
        fprintf(stderr, "File opening error (" #name ") in %s (%s:%d)\n", __func__, __FILE__, __LINE__);    \
                                                                                                            \
    FILE* name = temp_##name; 

#define SAFE_SNPRINTF(str, size, ...)                                                                       \
    int snprintf_check_##str = snprintf(str, size, __VA_ARGS__);                                            \
                                                                                                            \
    if (snprintf_check_##str < 0)                                                                           \
        fprintf(stderr, "snprintf error (" #str ") in %s (%s:%d)\n", __func__, __FILE__, __LINE__);


#define SAFE_FSTAT(describtor, ptr_to_stat_struct)                                                          \
    int stat_check_##file = fstat(describtor, ptr_to_stat_struct);                                          \
                                                                                                            \
    if (stat_check_##file == -1)                                                                            \
        fprintf(stderr, "File stat error in function %s in %s:%d\n", __func__, __FILE__, __LINE__);         \
    

#define SAFE_FREAD(buffer, size_of_elem, count_of_elem, file)                                                                               \
    int fread_check_##file = fread(buffer, size_of_elem, count_of_elem, file);                                                              \
                                                                                                                                            \
    if (fread_check_##file < count_of_elem)                                                                                                 \
        fprintf(stderr, "Warning: error in fread or fread did not read any symbols (%s in %s:%d)\n", __func__, __FILE__, __LINE__);         \

#define XOR(logic_1, logic_2)                                       \
    ( (logic_1) && ! (logic_2) ) || ( ! (logic_1) && (logic_2) )

#define DATA(node)       node->data
#define D_OPER(node)     node->data.oper
#define D_NUM(node)      node->data.num
#define D_VAR(node)      node->data.var
#define D_VAR_VAL(node)  node->data.var->value
#define D_VAR_NAME(node) node->data.var->name
#define TYPE(node)       node->type
#define PRIO(node)       Oper_info_arr[ D_OPER(node) ].prio
#define LEFT(node)       node->left
#define RIGHT(node)      node->right
#define PARENT(node)     node->parent
#define ROOT(tree)       tree->root
#define DISK(tree)       tree->disk
#define DISK_BUF(tree)   tree->disk->buffer
#define DISK_SIZE(tree)  tree->disk->size
#define VAR(var_ptr)     *(var_ptr->name)

#endif