#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <sys/stat.h>

#include "types.h"
#include "Logfile.h"
#include "utils.h"
#include "disk.h"
#include "tree.h"
#include "verify.h"
#include "dump.h"

#define DATA(node)      node->data
#define D_OPER(node)    node->data.oper
#define D_NUM(node)     node->data.num
#define D_VAR(node)     node->data.var
#define TYPE(node)      node->type
#define LEFT(node)      node->left
#define RIGHT(node)     node->right
#define ROOT(tree)      tree->root
#define DISK(tree)      tree->disk
#define DISK_BUF(tree)  tree->disk->buffer
#define DISK_SIZE(tree) tree->disk->size

Tree_t* Create_Tree_from_disk(const char* input_file_name) {
    assert(input_file_name);

    SAFE_FOPEN(disk_file, input_file_name, "r")

    Disk_t* disk_buf = Create_tree_buf_from_disk(disk_file);

    size_t      cur_pos = 0;
    TreeNode_t* root    = Create_Node_from_disk(&cur_pos, disk_buf);
    
    SAFE_CALLOC(tree, 1, Tree_t)

    DISK(tree) = disk_buf;
    
    ROOT(tree) = root;

    return tree;   
}

TreeNode_t* Create_Node_from_disk(size_t* cur_pos, Disk_t* disk_buf) {
    assert(cur_pos);
    assert(disk_buf);

    const int NIL_LEN = strlen("nil");

    char* buffer     = disk_buf->buffer;
    size_t disk_size = disk_buf->size;

    ONDEBUG( Dump_disk_buffer(disk_buf->buffer, *cur_pos, disk_buf->size); )

    *cur_pos += skip_space(buffer, disk_size, *cur_pos);
    
    if (buffer[*cur_pos] == '(') 
    {
        TreeNode_t* new_node = Node_Ctor_empty();
        (*cur_pos)++ ;

        Data_Type type = UNKNOWM_TYPE;
        char* data_str = Read_Node_Name_from_disk(cur_pos, disk_buf);

        DATA(new_node) = Identify_Data_type(data_str, &type);
        TYPE(new_node) = type;


        LEFT(new_node)  = Create_Node_from_disk(cur_pos, disk_buf);
        RIGHT(new_node) = Create_Node_from_disk(cur_pos, disk_buf);
        
        (*cur_pos)++ ;

        return new_node;
    }

    else if ( Is_nil(*cur_pos, disk_buf) ) 
    {
        (*cur_pos) += NIL_LEN;
        *cur_pos += skip_space(buffer, disk_size, *cur_pos);
        return NULL;
    }

    fprintf(stderr, "%s in %s:%d: Unknown symbol in buffer: %c (ANSI: %d) in position: %d\n", __func__, __FILE__, __LINE__, buffer[*cur_pos], buffer[*cur_pos], *cur_pos);
    return NULL;
}

NodeData_t Identify_Data_type (char* data_str, Data_Type* type) {
    assert(data_str);
    assert(type);

    NodeData_t found_value;
    found_value.num = 0;

    for (size_t oper_arr_idx = 0; oper_arr_idx < OPER_COUNT; oper_arr_idx++ ) 
    {
        if ( strcmp(Oper_info_arr[oper_arr_idx].name, data_str) == 0) 
        {
            found_value.oper = Oper_info_arr[oper_arr_idx].code; 
            *type = OPER;
            return found_value;
        }
    }

    for (size_t var_arr_idx = 0; var_arr_idx < VAR_COUNT; var_arr_idx++ ) 
    {
        if ( strcmp(Var_info_arr[var_arr_idx].name, data_str) == 0) 
        {
            found_value.var = &Var_info_arr[var_arr_idx]; 
            *type = VAR;
            return found_value;
        }
    }

    double strtod_return = strtod(data_str, NULL);
    if ( ! IS_DBL_EQ_0(strtod_return) )
    {
        found_value.num = strtod_return;
        *type = NUM;
        return found_value;
    }

    if (data_str[0] == '0' && 
        data_str[1] == '\0') 
    {
        found_value.num = 0;
        *type = NUM;
        return found_value;
    }

    fprintf(stderr, "Identify_Data_type: unknown type of data\n");
    return found_value;
}

char* Read_Node_Name_from_disk(size_t* cur_pos, Disk_t* disk_buf) {
    assert(cur_pos);
    assert(disk_buf);
    
    char*  buffer    = disk_buf->buffer;
    size_t disk_size = disk_buf->size;

    *cur_pos += skip_space(buffer, disk_size, *cur_pos);

    char* start_of_str = buffer + (*cur_pos);

    size_t node_name_len = 0;

    int sscanf_check = sscanf(start_of_str, " \"%*[^\"]\"%n", &node_name_len);
    // if (sscanf_check == EOF || sscanf_check == 0)
    //     fprintf(stderr, "Warning: sscanf returned %d in %s: %s:%d\n", sscanf_check, __func__, __FILE__, __LINE__);

    *cur_pos += node_name_len;

    *( buffer + (*cur_pos) - 1) = '\0';

    return start_of_str + 1;
}

Disk_t* Create_tree_buf_from_disk(FILE* input_file) {
    assert(input_file);

    SAFE_CALLOC(disk, 1, Disk_t)

    struct stat file_info;

    int file_descriptor = fileno(input_file);

    SAFE_FSTAT(file_descriptor, &file_info)

    size_t size_of_file = file_info.st_size;

    SAFE_CALLOC(tree_buf, size_of_file + 1, char)    

    SAFE_FREAD(tree_buf, sizeof(char), size_of_file, input_file)
    tree_buf[size_of_file] = '\0';
    
    disk->buffer = tree_buf;
    disk->size   = size_of_file;

    return disk;
}

int Is_nil(size_t cur_pos, Disk_t* disk_buf) {
    assert(disk_buf);

    char* buffer = disk_buf->buffer;

    if( buffer[cur_pos]   == 'n' &&
        buffer[++cur_pos] == 'i' &&
        buffer[++cur_pos] == 'l' )
    {
        return IS_NIL;
    }

    return NOT_NIL;
}

TreeErr_t Dump_Node_preorder(const TreeNode_t* node, FILE* output_file) {
    assert(node);

    fprintf(output_file, "(");

    switch ( TYPE(node) )
    {
    case OPER:
        fprintf(output_file, "\"%d\"", D_OPER(node));
        break;

    case NUM:
        fprintf(output_file, "\"%lg\"", D_NUM(node));
        break;

    case VAR:
        fprintf(output_file, "\"%d\"", D_VAR(node));
        break;
        
    default:
        break;
    }

    if (Is_Leaf_Node( (TreeNode_t*) node ) == IS_LEAF)
        fprintf(output_file, " nil nil");

    if (node->left)
        Dump_Node_preorder(node->left, output_file);

    if (node->right)
        Dump_Node_preorder(node->right, output_file);

    fprintf(output_file, ")");

    return END_WITH_SUC;
}   