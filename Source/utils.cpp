#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#include "types.h"
#include "Logfile.h"
#include "disk.h" 
#include "utils.h"
#include "tree.h"
#include "verify.h"
#include "dump.h"

int skip_space(char* buffer, size_t size_of_buf, size_t cur_idx) {
    assert(buffer);

    if ( ! buffer ) {
        fprintf(stderr, "skip_space: NULL pointer to Stream file\n");
        return -1;
    }

    if (cur_idx >= size_of_buf) {
        fprintf(stderr, "skip_space: cur_idx out of bufferfile\n");
        return -1;
    }

    size_t idx = cur_idx;
    int count_of_space = 0;

    while( idx < size_of_buf &&
           isspace(buffer[idx]) ) 
    {
        count_of_space++ ;
        idx++ ;
    }

    return count_of_space;
}


ArgsCount Is_unary_oper(Operators oper_code) {

    if (oper_code > OP_UNARY)
        return ONE_ARG;

    return TWO_ARG;
}

Bools Compare_Son_with_Num(TreeNode_t* node, NodeSon son, double value, Compare relation) {
    assert(node);

    TreeNode_t* son_node = NULL;
    Bools       result   = FALSE;

    if (son == SON_L) 
        son_node = LEFT(node);

    else if (son == SON_R)
        son_node = RIGHT(node);

    else {
        fprintf(stderr, "Is_Value_Eq: incorrect son parametr\n");
        return FALSE;    
    }

    if ( ! son_node)                   
        return FALSE;

    if ( TYPE(son_node) != TYPE_NUM )
        return FALSE;


    if (relation == EQUAL) {
        result = ( Double_compare( D_NUM(son_node), value ) == EQUAL ) ? TRUE : FALSE;

    } else if (relation == MORE) {
        result = ( Double_compare( D_NUM(son_node), value ) == MORE ) ? TRUE : FALSE;
    
    } else {
        result = ( Double_compare( D_NUM(son_node), value ) == LESS ) ? TRUE : FALSE;
    }

    return result;
}

Bools Is_type_num(TreeNode_t* node, NodeSon son) {
    assert(node);

    TreeNode_t* son_node = NULL;

    if (son == SON_L) 
        son_node = LEFT(node);

    else if (son == SON_R)
        son_node = RIGHT(node);

    else {
        fprintf(stderr, "Is_Type_Num: incorrect son parametr\n");
        return FALSE;
    }

    return ( TYPE(son_node) == TYPE_NUM ) ? TRUE : FALSE;
}

Compare Double_compare(double num_1, double num_2) {

    const double EPSILON = 1e-10;
    double delta = num_1 - num_2;

    if (delta > EPSILON)
        return MORE;

    else if (delta < -EPSILON)
        return LESS;

    return EQUAL;
} 

double Set_Var_Value(const char* var_name, double new_value) {
    assert(var_name);

    for (size_t idx = 0; idx < VAR_COUNT; idx++) 
    {
        if (strcmp(var_name, Var_info_arr[idx].name) == 0)
        {
            Var_info_arr[idx].value = new_value;
            return new_value;
        }
    }

    fprintf(stderr, "Set_Var_Value: incorrect variable name\n");
    return NAN; 
}

double Get_Var_Value(const char* var_name) {
    assert(var_name);

    for (size_t idx = 0; idx < VAR_COUNT; idx++) 
    {
        if (strcmp(var_name, Var_info_arr[idx].name) == 0)
            return Var_info_arr[idx].value;
    }

    fprintf(stderr, "Get_Var_Value: incorrect variable name\n");
    return NAN;     
}

VarArr_t* Get_Var_Ptr(const char* var_name) {
    assert(var_name);

    int var_ansi = *var_name;

    for (size_t idx = 0; idx < VAR_COUNT; idx++) 
    {
        if (*(Var_info_arr[idx].name) == var_ansi)
            return &Var_info_arr[idx];
    }

    fprintf(stderr, "Get_Var_Value: incorrect variable name\n");
    return NULL;   
}

double make_double(int decim, int fract) {
    
    if (decim < 0) {
        fprintf(stderr, "make_double: decimal part is negative\n");
        decim = -decim;
    }

    if (fract < 0) {
        fprintf(stderr, "make_double: fractional part is negative\n");
        fract = -fract;
    }

    double result = fract;

    while(result >= 1) {
        result /= 10;
    }

    result += decim;

    return result;    
}

int is_int(double num) {
    double int_part;
    return modf(num, &int_part) == 0.0;
}