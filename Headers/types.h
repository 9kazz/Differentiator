#ifndef TYPES_H
#define TYPES_H

#include <stdio.h>

enum Operators {
    ADD = 0,
    SUB = 1
};

enum Data_Type {
    UNKNOWM_TYPE = 0,
    OPER         = 1,
    NUM          = 2,
    VAR          = 3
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
};

struct Disk_t {
    char*  buffer;
    size_t size;
};

struct OperArr_t {
    char*     name;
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