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
#define CTOR_TAN(left_son)             Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_TAN}, left_son, NULL)
#define CTOR_COT(left_son)             Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_COT}, left_son, NULL)

#define CTOR_ASIN(left_son)            Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_ASIN}, left_son, NULL)
#define CTOR_ACOS(left_son)            Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_ACOS}, left_son, NULL)
#define CTOR_ATAN(left_son)            Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_ATAN}, left_son, NULL)
#define CTOR_ACOT(left_son)            Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_ACOT}, left_son, NULL)

#define CTOR_SINH(left_son)            Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_SINH}, left_son, NULL)
#define CTOR_COSH(left_son)            Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_COSH}, left_son, NULL)
#define CTOR_TANH(left_son)            Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_TANH}, left_son, NULL)
#define CTOR_COTH(left_son)            Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_COTH}, left_son, NULL)

#define CTOR_EXP(left_son)             Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_EXP}, left_son, NULL)
#define CTOR_LN(left_son)              Node_Ctor(TYPE_OPER, (NodeData_t) {.oper = OP_LN}, left_son, NULL)    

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
    char*    str     = disk_buf->buffer;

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

    ONDEBUG(printf("Gen: [%s]\n", *str);)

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

    ONDEBUG(printf("Equ: %s\n", *str);)

    char* str_before = *str;

    TreeNode_t* result    = NULL;
    TreeNode_t* right_son = NULL;
      
    result = Get_Term(str);

    while(**str == '+' || **str == '-') 
    {
        int oper = **str;
        (*str)++ ;

        TreeNode_t* right_son = Get_Term(str);

        if (oper == '+')  
            result = CTOR_ADD(result, right_son);
        else
            result = CTOR_SUB(result, right_son);              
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

    ONDEBUG(printf("Ter: %s\n", *str);)

    char* str_before = *str;

    TreeNode_t* result    = NULL;
    TreeNode_t* right_son = NULL;
      
    result = Get_Power(str);

    while(**str == '*' || **str == '/') 
    {
        int oper = **str;
        (*str)++ ;

        right_son = Get_Power(str);

        if (oper == '*')  
            result = CTOR_MUL(result, right_son);
        else
            result = CTOR_DIV(result, right_son);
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

    ONDEBUG(printf("Pow: %s\n", *str);)

    char* str_before = *str;

    TreeNode_t* result    = NULL;
    TreeNode_t* right_son = NULL;
      
    result = Get_Primary(str);

    if (**str == '^') 
    {
        (*str)++ ;

        right_son = Get_Primary(str);

        result = CTOR_POW(result, right_son);
    }

    if (str_before == *str) 
    {
        fprintf(stderr, "Get_Term: Sintax error\n");
        return NULL;
    }

    return result;
}

#define RETURN_WITH_FREE(value_to_return)   \
    result = (value_to_return);             \
    free(token);                            \
    ONDEBUG(printf("Pri out: %s\n", *str);) \
    return result;
    
TreeNode_t* Get_Primary(char** str) 
{
    assert(str);
    assert(*str);

    ONDEBUG(printf("Pri: %s\n", *str);)

    char* str_before = *str;

    TreeNode_t* result = NULL;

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

    ONDEBUG(printf("Pri out: %s\n", *str);)

        return result;
    }

    if ( ! isalpha(**str) )
        return Get_Number(str);

    const int MAX_TOKEN_LEN = 64;
    SAFE_CALLOC(token, MAX_TOKEN_LEN, char)

    size_t cur_token_len = 0;

    while ( isalpha(**str) || isdigit(**str) ||
            **str == '_'   || **str == '{'   ||  **str == '}' )
    {
        token[cur_token_len++] = **str;

        if (cur_token_len >= MAX_TOKEN_LEN) 
        {
            ONDEBUG(fprintf(stderr, "Get_Primary: token buffer overflow\n");)
            RETURN_WITH_FREE( NULL );
        }

        (*str)++ ;
    }

    if (**str == '(') 
    {
        RETURN_WITH_FREE( Get_Unary(str, token) );
    }

    RETURN_WITH_FREE( Get_Variable(str, token) );
}
#undef RETURN_WITH_FREE

TreeNode_t* Get_Unary(char** str, char* oper_str) 
{
    assert(str);
    assert(*str);
    assert(oper_str);

    ONDEBUG(printf("Una: %s\n", *str); printf("una: [%s]\n", oper_str);)

    Operators   oper_code = OP_UNKNOWN;

    (*str)++ ;
    TreeNode_t* left_son  = Get_Equation(str);

    if (**str != ')') 
    {
        fprintf(stderr, "Get_Unary: Sintax error. Not closed brackets\n");
        return NULL;
    }

    (*str)++ ;

    for (size_t idx = 0; idx < OPER_COUNT; idx++) 
    {
        if (strcmp(oper_str, Oper_info_arr[idx].symbol) == 0)
        {
            oper_code = Oper_info_arr[idx].code;
            break;
        }
    }

    switch (oper_code)
    {
        case OP_UNKNOWN: 
            ONDEBUG(fprintf(stderr, "Get_Unary: unknown oper\n");)
            return NULL; 

        case OP_SQRT:    return CTOR_SQRT(left_son);

        case OP_SIN:     return CTOR_SIN (left_son);
        case OP_COS:     return CTOR_COS (left_son);
        case OP_TAN:     return CTOR_TAN (left_son);
        case OP_COT:     return CTOR_COT (left_son);

        case OP_ASIN:    return CTOR_ASIN(left_son);
        case OP_ACOS:    return CTOR_ACOS(left_son);
        case OP_ATAN:    return CTOR_ATAN(left_son);
        case OP_ACOT:    return CTOR_ACOT(left_son);

        case OP_SINH:    return CTOR_SINH(left_son);
        case OP_COSH:    return CTOR_COSH(left_son);
        case OP_TANH:    return CTOR_TANH(left_son);
        case OP_COTH:    return CTOR_COTH(left_son);

        case OP_EXP:     return CTOR_EXP (left_son);
        case OP_LN:      return CTOR_LN  (left_son);
        
        default:  
            fprintf(stderr, "Get_Unary: operation error\n");
            return NULL;
    }    

    return NULL;
}

TreeNode_t* Get_Variable(char** str, char* var_str) 
{
    assert(str);
    assert(*str);
    assert(var_str);

    ONDEBUG(printf("Var: %s\n", *str);)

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

    return result;
}

TreeNode_t* Get_Number(char** str)
{
    assert(str);
    assert(*str);

    ONDEBUG(printf("Num: %s\n", *str);)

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
#undef CTOR_TAN
#undef CTOR_COT
#undef CTOR_ASIN
#undef CTOR_ACOS
#undef CTOR_ATAN
#undef CTOR_ACOT
#undef CTOR_SINH
#undef CTOR_COSH
#undef CTOR_TANH
#undef CTOR_COTH
#undef CTOR_LN
#undef CTOR_EXP
#undef cpy_L
#undef cpy_R
#undef dif_L
#undef dif_R
#undef _neg_
#undef CTOR_CONST
#undef CTOR_VAR