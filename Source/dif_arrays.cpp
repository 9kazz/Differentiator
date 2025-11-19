#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "types.h"

const int OPER_COUNT = 2;
const int VAR_COUNT  = 1;

OperArr_t Oper_info_arr[OPER_COUNT] = {
    {"+", ADD},
    {"-", SUB}
};

VarArr_t Var_info_arr[VAR_COUNT] = {
    {"x", 13}
};