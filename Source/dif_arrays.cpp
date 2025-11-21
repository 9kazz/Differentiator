#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "types.h"

const int OPER_COUNT = 13;
const int VAR_COUNT  = 3;

#define ONE_OPER_INFO(name, symbol)     \
    {#name, #symbol, OP_##name}
    
OperArr_t Oper_info_arr[OPER_COUNT] = {
    ONE_OPER_INFO(ADD, +),
    ONE_OPER_INFO(SUB, -),
    ONE_OPER_INFO(MUL, *),
    ONE_OPER_INFO(DIV, /),
    ONE_OPER_INFO(LOG, log),
    ONE_OPER_INFO(POW, ^),

    ONE_OPER_INFO(SIN, sin),
    ONE_OPER_INFO(COS, cos),
    ONE_OPER_INFO(TAN, tan),
    ONE_OPER_INFO(SH,  sh),
    ONE_OPER_INFO(CH,  ch),
    ONE_OPER_INFO(EXP, exp),
    ONE_OPER_INFO(LN, ln),

};

VarArr_t Var_info_arr[VAR_COUNT] = {
    {"x", 13},
    {"y", 0},
    {"z", 0}
};