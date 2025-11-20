#ifndef TYPES_H
#define TYPES_H

#include <stdio.h>

enum Operators {
    OP_ADD =  0,
    OP_SUB =  1,
    OP_MUL =  2,
    OP_DIV =  3,
    OP_SIN =  4,
    OP_COS =  5,
    OP_TAN =  6,
    OP_SH  =  7,
    OP_CH  =  8,
    OP_EXP =  9,
    OP_LN  = 10,
    OP_POW = 11
};

enum Data_Type {
    TYPE_UNKNOWM = 0,
    TYPE_OPER    = 1,
    TYPE_NUM     = 2,
    TYPE_VAR     = 3
};

enum Is_leaf_checking {
    IS_LEAF  = 1,
    NOT_LEAF = 0
};

union  NodeData_t;

struct TreeNode_t;
struct Disk_t;
struct Tree_t;

struct OperArr_t;
struct VarArr_t;

typedef NodeData_t TreeElem_t;
typedef int        TreeErr_t;

struct Tree_t {
    TreeNode_t* root;
    Disk_t*     disk;
};

union NodeData_t {
    Operators oper;
    double    num;
    VarArr_t* var;
};

struct TreeNode_t {
    TreeElem_t  data;
    Data_Type   type;
    TreeNode_t* left;
    TreeNode_t* right;
    TreeNode_t* parent;
};

struct Disk_t {
    char*  buffer;
    size_t size;
};

struct OperArr_t {
    char*     name;
    char*     symbol;
    Operators code;
};

struct VarArr_t {
    char*  name;
    double value;
};

extern OperArr_t Oper_info_arr[];
extern VarArr_t  Var_info_arr[];

extern const int OPER_COUNT;
extern const int VAR_COUNT;

#endif 