#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "types.h"

const int OPER_COUNT = 21;
const int VAR_COUNT  =  6;

#define ONE_OPER_INFO(name, symbol, prio)     \
    {#name, #symbol, OP_##name, prio}
    
OperArr_t Oper_info_arr[OPER_COUNT] = {
    ONE_OPER_INFO(ADD, +,       PRIO_ONE),
    ONE_OPER_INFO(SUB, -,       PRIO_ONE),
    ONE_OPER_INFO(MUL, *,       PRIO_TWO),
    ONE_OPER_INFO(DIV, /,       PRIO_TWO),
    ONE_OPER_INFO(LOG, log,     PRIO_THREE),
    ONE_OPER_INFO(POW, ^,       PRIO_THREE),

    ONE_OPER_INFO(SQRT, sqrt,   PRIO_THREE),
    ONE_OPER_INFO(SIN,  sin,    PRIO_THREE),
    ONE_OPER_INFO(COS,  cos,    PRIO_THREE),
    ONE_OPER_INFO(TAN,  tan,    PRIO_THREE),
    ONE_OPER_INFO(COT,  cot,    PRIO_THREE),
    ONE_OPER_INFO(ASIN, arcsin, PRIO_THREE),
    ONE_OPER_INFO(ACOS, arccos, PRIO_THREE),
    ONE_OPER_INFO(ATAN, arctan, PRIO_THREE),
    ONE_OPER_INFO(ACOT, arccot, PRIO_THREE),
    ONE_OPER_INFO(SINH, sh,     PRIO_THREE),
    ONE_OPER_INFO(COSH, ch,     PRIO_THREE),
    ONE_OPER_INFO(ASIN, th,     PRIO_THREE),
    ONE_OPER_INFO(COTH, cth,    PRIO_THREE),
    ONE_OPER_INFO(EXP,  exp,    PRIO_THREE),
    ONE_OPER_INFO(LN,   ln,     PRIO_THREE)
};

VarArr_t Var_info_arr[VAR_COUNT] = {
    {"x", 13},
    {"y",  0},
    {"z",  0},
    {"x_{0}", 0},
    {"y0", 0},
    {"z0", 0}
};