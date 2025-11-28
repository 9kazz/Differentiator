#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <sys/stat.h>
#include <ctype.h>

#include "types.h"
#include "Logfile.h"
#include "utils.h"
#include "disk.h"
#include "tree.h"
#include "verify.h"
#include "dump.h"
#include "differentiator.h"

#define CTOR_ADD(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_ADD}, left_son, right_son)
#define CTOR_SUB(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_SUB}, left_son, right_son)
#define CTOR_MUL(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_MUL}, left_son, right_son)
#define CTOR_DIV(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_DIV}, left_son, right_son)
#define CTOR_POW(left_son, right_son)  Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_POW}, left_son, right_son)
#define CTOR_SQRT(left_son)            Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_SQRT}, left_son, NULL)
#define CTOR_SIN(left_son)             Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_SIN}, left_son, NULL)
#define CTOR_COS(left_son)             Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_COS}, left_son, NULL)
#define CTOR_SINH(left_son)            Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_SINH}, left_son, NULL)
#define CTOR_COSH(left_son)            Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_COSH}, left_son, NULL)
#define CTOR_LN(left_son)              Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_LN}, left_son, NULL)    
#define CTOR_EXP(left_son)             Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_EXP}, left_son, NULL)
#define dif_L                          Derivation_func( LEFT(node),  var, mode )
#define dif_R                          Derivation_func( RIGHT(node), var, mode )
#define cpy_L                          Node_Copy( LEFT(node)  )
#define cpy_R                          Node_Copy( RIGHT(node) )
#define _neg_(expression)              CTOR_MUL( Node_Ctor(TYPE_NUM, (NodeData_t) {.num = -1}, NULL, NULL),  expression)           
#define CTOR_CONST(number)             Node_Ctor(TYPE_NUM,  (NodeData_t) {.num = number}, NULL, NULL)
#define CTOR_VAR(var_name)             Node_Ctor(TYPE_VAR,  (NodeData_t) {.var  = Get_Var_Ptr(var_name)},  NULL, NULL)

Tree_t* Create_Tree_from_disk(const char* input_file_name) {
    assert(input_file_name);

    SAFE_FOPEN(disk_file, input_file_name, "r")

    Disk_t* disk_buf = Create_tree_buf_from_disk(disk_file);
    char* str        = disk_buf->buffer;

    SAFE_CALLOC(tree, 1, Tree_t)

    DISK(tree) = disk_buf;
    
    ROOT(tree) = Get_General(&str);

    return tree;
}

Disk_t* Create_tree_buf_from_disk(FILE* input_file) {
    assert(input_file);

    SAFE_CALLOC(disk, 1, Disk_t)

    struct stat file_info;

    int file_descriptor = fileno(input_file);

    SAFE_FSTAT(file_descriptor, &file_info)

    size_t size_of_file = file_info.st_size + 1;

    SAFE_CALLOC(tree_buf, size_of_file + 1, char)    

    SAFE_FREAD(tree_buf, sizeof(char), size_of_file, input_file)

    tree_buf[size_of_file - 1] = '$';
    tree_buf[size_of_file]     = '\0';
    
    disk->buffer = tree_buf;
    disk->size   = size_of_file;

    return disk;
}

TreeNode_t* Get_General(char** str) 
{    
    assert(str);
    assert(*str);    

printf("Gen: %s\n", *str);
    TreeNode_t* result = Get_Equation(str); 
    
    if (**str != '$') 
    {
        fprintf(stderr, "GetG: Sintax error\n");
        return NULL;
    }

    (*str)++ ;
    return result;
}

TreeNode_t* Get_Equation(char** str) 
{
    assert(str);
    assert(*str);    
printf("Equ: %s\n", *str);
    char* str_before = *str;

    TreeNode_t* result    = NULL;
    TreeNode_t* left_son  = NULL;
    TreeNode_t* right_son = NULL;
      
    result = left_son = Get_Term(str);

    while(**str == '+' || **str == '-') 
    {
        int oper = **str;
        (*str)++ ;

        TreeNode_t* right_son = Get_Term(str);

        if (oper == '+')  
            result = CTOR_ADD(left_son, right_son);
        else
            result = CTOR_SUB(left_son, right_son);              
    }

    if (str_before == *str) 
    {
        fprintf(stderr, "Get_Term: Sintax error\n");
        return NULL;
    }

    return result;
}

TreeNode_t* Get_Term(char** str) 
{
    assert(str);
    assert(*str);
printf("Ter: %s\n", *str);
    char* str_before = *str;

    TreeNode_t* result    = NULL;
    TreeNode_t* left_son  = NULL;
    TreeNode_t* right_son = NULL;
      
    result = left_son = Get_Power(str);

    while(**str == '*' || **str == '/') 
    {
        int oper = **str;
        (*str)++ ;

        right_son = Get_Power(str);

        if (oper == '*')  
            result = CTOR_MUL(left_son, right_son);
        else
            result = CTOR_DIV(left_son, right_son);
    }

    if (str_before == *str) 
    {
        fprintf(stderr, "Get_Term: Sintax error\n");
        return NULL;
    }

    return result;
}

TreeNode_t* Get_Power(char** str) 
{
    assert(str);
    assert(*str);
printf("Pow: %s\n", *str);
    char* str_before = *str;

    TreeNode_t* result    = NULL;
    TreeNode_t* left_son  = NULL;
    TreeNode_t* right_son = NULL;
      
    result = left_son = Get_Primary(str);

    if (**str == '^') 
    {
        (*str)++ ;

        right_son = Get_Primary(str);

        result = CTOR_POW(left_son, right_son);
    }

    if (str_before == *str) 
    {
        fprintf(stderr, "Get_Term: Sintax error\n");
        return NULL;
    }

    return result;
}

TreeNode_t* Get_Primary(char** str) 
{
    assert(str);
    assert(*str);
printf("Pri: %s\n", *str);
    char* str_before = *str;

    TreeNode_t* result    = NULL;
    TreeNode_t* left_son  = NULL;
    TreeNode_t* right_son = NULL;

    if (**str == '(')
    {
        (*str)++ ;
        result = Get_Equation(str);

        if (**str != ')') 
        {
            fprintf(stderr, "Get_Primary: Sintax error. Not closed brackets\n");
            return NULL;
        }

        (*str)++ ;

    } else {
        result = Get_Unary(str);
    }

    return result;
}

TreeNode_t* Get_Unary(char** str) 
{
    assert(str);
    assert(*str);
printf("Una: %s\n", *str);
    char* str_before = *str;

    TreeNode_t* result   = NULL;
    TreeNode_t* left_son = NULL;

    if ( ! isalpha(**str) )
        return Get_Number(str);

    const int MAX_OPER_LEN = 16;
    SAFE_CALLOC(oper_str, MAX_OPER_LEN, char)

    size_t len_oper = 0;
    while ( isalpha( (*str)[len_oper] ) && len_oper < MAX_OPER_LEN ) 
    {
        oper_str[len_oper] = (*str)[len_oper];
        len_oper++ ;
    }

    switch (Identify_Oper(oper_str))
    {
        case OP_UNKNOWN: return Get_Variable(str, oper_str);
        
        case OP_EXP:     result = CTOR_EXP(left_son); break; //TODO: left_son


        default:  
            result = NULL;
            fprintf(stderr, "Get_Unary: operation error\n");
            break;
    }    

    if (str_before == *str) {
        fprintf(stderr, "Get_Unary: Sintax error\n");
        return NULL;
    }

    *str += len_oper;
    return result;
}

TreeNode_t* Get_Variable(char** str, char* var_str) 
{
    assert(str);
    assert(*str);
    assert(var_str);
printf("Var: %s\n", *str);
    TreeNode_t* result  = NULL;
    size_t      len_var = strlen(var_str);

    for (size_t idx = 0; idx < VAR_COUNT; idx++) 
    {
        if (strcmp(var_str, Var_info_arr[idx].name) == 0)
        {
            result = CTOR_VAR( Var_info_arr[idx].name );
            break;
        }
    }

    if ( ! result )
        fprintf(stderr, "Get_Variable: unknown variable\n");

    *str += len_var; 
printf("Var out: %s\n", *str);
    free(var_str);
    return result;
}

TreeNode_t* Get_Number(char** str)
{
    assert(str);
    assert(*str);
printf("Num: %s\n", *str);
    char* str_before = *str;

    int val_decim = 0;
    int val_fract = 0;

    for (int is_fract_part = 0;  '0' <= **str && **str <= '9' || **str == '.';  (*str)++) 
    {
        if (**str == '.') 
        {
            if (is_fract_part == 1) 
            {
                fprintf(stderr, "Get_Number: Sintax error. More than one dots in number.\n");
                return NULL;
            }

            is_fract_part = 1;
            continue;
        }
        
        if (is_fract_part) 
            val_fract = val_fract * 10 + (**str - '0');
        else
            val_decim = val_decim * 10 + (**str - '0');
    }

    if (str_before == *str) {
        fprintf(stderr, "Get_Number: Sintax error\n");
        return NULL;
    }
printf("Num out: %s\n", *str);
    return CTOR_CONST( make_double(val_decim, val_fract) );
}

Operators Identify_Oper(char* oper_str) {
    assert(oper_str);

    Operators result = OP_UNKNOWN;

    for (size_t idx = 0; idx < OPER_COUNT; idx++) 
    {
        if (strcmp(oper_str, Oper_info_arr[idx].name) == 0) 
        {
            result = Oper_info_arr[idx].code;
            break;
        }
    }

    return result;
}

#undef CTOR_ADD
#undef CTOR_SUB
#undef CTOR_MUL
#undef CTOR_DIV
#undef CTOR_POW
#undef CTOR_SIN
#undef CTOR_COS
#undef CTOR_LN
#undef CTOR_EXP
#undef cpy_L
#undef cpy_R
#undef dif_L
#undef dif_R
#undef _neg_
#undef CTOR_CONST
#undef CTOR_VAR