#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <math.h>

#include "types.h"
#include "Logfile.h"
#include "disk.h" 
#include "utils.h"
#include "tree.h"
#include "verify.h"
#include "dump.h"
#include "differentiator.h"
#include "optimization.h"
#include "taylor.h"
#include "plot.h"

#define D_OPER(node)     node->data.oper
#define D_NUM(node)      node->data.num
#define D_VAR_VAL(node)  node->data.var->value
#define D_VAR_NAME(node) node->data.var->name
#define TYPE(node)       node->type
#define LEFT(node)       node->left
#define RIGHT(node)      node->right
#define ROOT(tree)       tree->root
#define DISK(tree)       tree->disk
#define DISK_BUF(tree)   tree->disk->buffer
#define DISK_SIZE(tree)  tree->disk->size

#define PRINTF_LOG(format, ...)  fprintf(Tex_Log, format, ##__VA_ARGS__);

Tree_t* Create_Derivated_Tree_Doc(Tree_t* tree, const char* var, double point) {
    assert(tree);
    assert(var);
    assert( ! isnan(point));
    
    const int TAYLOR_ORDER  =  5;
    const double DOMAIN_MIN = -5;
    const double DOMAIN_MAX =  5;

    const char* postfix = "_{0}";
    SAFE_CALLOC(point_name, strlen(var) + strlen(postfix) + 1, char);
    strcpy(point_name, var);
    point_name = strcat(point_name, postfix);

    //------------------------------------------------------------------------------------------------------------------------------------------

    PRINTF_LOG("\\documentclass{article}\n");
    PRINTF_LOG("\\usepackage{amsmath}\n\\usepackage[T2A]{fontenc}\n\\usepackage[utf8]{inputenc}\n\\usepackage[russian]{babel}\n");
    PRINTF_LOG("\\begin{document}\n");

    //------------------------------------------------------------------------------------------------------------------------------------------

    PRINTF_LOG("\\begin{titlepage}\n\\centering\n");
    PRINTF_LOG("{\\LARGE\\bfseries Краткое пособие по призыву Сатаны в домашних условиях\\par}\n");
    PRINTF_LOG("\\vspace{1cm}");
    PRINTF_LOG("{\\large Казунин Георгий\\par}\n");
    PRINTF_LOG("{\\large Студент 1 курса ФРКТ МФТИ\\par}\n");
    PRINTF_LOG("\\vfill\n");
    PRINTF_LOG("{\\large " __TIME__ ", " __DATE__ " \\par}\n");
    PRINTF_LOG("\\end{titlepage}\n\n");

    //------------------------------------------------------------------------------------------------------------------------------------------

    PRINTF_LOG("\\section{Найдем производную функции} $f(%s) = ", var);
    Dump_Node_to_LaTeX( ROOT(tree) );
    PRINTF_LOG("$\n\\newline\\newline\n");

    PRINTF_LOG("Внимательный читатель сразу заметит, что производная данной функции есть ни что иное, как \n$ \\frac{d}{d%s} f(%s) =", var, var);
    TreeNode_t* temp_dif_tree = Derivation_func(ROOT(tree), var, NOT_PRINT);
    Dump_Node_to_LaTeX(temp_dif_tree);
    Node_Dtor(temp_dif_tree);
    PRINTF_LOG("$\n\\newline\\newline\n");

    PRINTF_LOG("Однако, для людей, неуверенно владеющих основами математического анализа, приведем подробное решение.\\newline\n");
    Tree_t* Derivated_tree = Create_Derivated_Tree(tree, var, PRINT);
    Graphic_Dump_Tree( ROOT(Derivated_tree), "Derivated tree");

    //------------------------------------------------------------------------------------------------------------------------------------------

    PRINTF_LOG("\\section{Вычислим значение производной в точке $%s$}\n", point_name);

    PRINTF_LOG("\\newlineЗначение столь тревиального выражение без труда можно сосчитать в уме, что и предлагается сделать любопытному читателю в качестве несложного упражнения.\n");

    PRINTF_LOG("\\newline\\newline $\\frac{d}{d%s} f(%s) = \n", var, var);
    Dump_Node_to_LaTeX( ROOT(Derivated_tree) );
    PRINTF_LOG("$, $ %s = %lg$\n\\newline\n", point_name, point);

    PRINTF_LOG("\\newline\nЗначение производной в точке равно %lg\n", Calculate_Tree(ROOT(Derivated_tree), var, point) );

    //------------------------------------------------------------------------------------------------------------------------------------------

    PRINTF_LOG("\\section{Разложим функцию в ряд Тейлора в окрестности точки $%s$}\n", point_name);

    PRINTF_LOG("\\newline\nПозволим себе вольность опустить долгие математические выкладки, и сразу перейдем к сути.");

    TreeNode_t* Taylor_tree = Taylor_Series_Expansion( ROOT(tree), var, point, TAYLOR_ORDER);

    PRINTF_LOG("\\newline\\newline $ f(%s) = \n", var);
    Dump_Node_to_LaTeX(Taylor_tree);

    if ( Double_compare(point, 0) == EQUAL ) {
        PRINTF_LOG(" + o(%s^{%d})$, $ %s = %lg$ \n\\newline\n", var, TAYLOR_ORDER, point_name, point);
    } else {
        PRINTF_LOG(" + o((%s - %lg)^{%d})$, $ %s = %lg$ \n\\newline\n", var, point, TAYLOR_ORDER, point_name, point);
    }

    Node_Dtor(Taylor_tree);

    //------------------------------------------------------------------------------------------------------------------------------------------

    PRINTF_LOG("\\section{Построение графиков}\n");

    Create_Plot_Func_and_Deriv(ROOT(tree), ROOT(Derivated_tree), var, DOMAIN_MIN, DOMAIN_MAX);

    //------------------------------------------------------------------------------------------------------------------------------------------

    PRINTF_LOG("\n\\end{document}\n");    

    free(point_name);

    return Derivated_tree;    
}

TreeErr_t Graphic_Dump_Tree(const TreeNode_t* root, const char* dump_info) {
    assert(root);

    static size_t dump_num = 1;

    static const size_t    MAX_STR_LEN  = 256;
    char image_name_str   [MAX_STR_LEN] = {0};
    char create_image_CMD [MAX_STR_LEN] = {0};

    SAFE_SNPRINTF(image_name_str, MAX_STR_LEN, "dump_files/image_%d.png", dump_num); 

    SAFE_FOPEN(graphviz_file, "dump_files/graphviz.txt", "w")

    Print_Tree_to_Graphviz(root, graphviz_file);

    fclose(graphviz_file);

    SAFE_SNPRINTF(create_image_CMD, MAX_STR_LEN, "dot -Tpng dump_files/graphviz.txt -o %s", image_name_str);

    system(create_image_CMD);

    Dump_Node_to_HTML(root, image_name_str, dump_info);

    ++dump_num;

    return END_WITH_SUC;
}

TreeErr_t Print_Tree_to_Graphviz(const TreeNode_t* root, FILE* output_file) {
    assert(root);
    assert(output_file);

    fprintf(output_file, "digraph Tree {\n");
    fprintf(output_file, "\trankdir = TB;\n");
    fprintf(output_file, "\tnode [" SHAPE STYLE " fillcolor = red, color = darkred, width = 1, height = 1];\n");
    fprintf(output_file, "\tedge [color = \"black\"];\n\n");

    Print_Node_to_Graphviz(root, output_file);

    fprintf(output_file, "\n}\n");

    return END_WITH_SUC;
}

TreeErr_t Print_Node_to_Graphviz(const TreeNode_t* node, FILE* output_file) {
    assert(node);
    assert(output_file);

    static int node_rank = 0;
    ++node_rank;
    
    if (node->left) 
        Print_Node_to_Graphviz(node->left, output_file);
    if (node->right)
        Print_Node_to_Graphviz(node->right, output_file);

    switch ( TYPE(node) )
    {
    case TYPE_OPER:
        if ( Is_Leaf_Node( (TreeNode_t*) node) == IS_LEAF ) {
            fprintf(output_file, "\tnode_%d [label = \" { type: OPER | val: %s | ptr: %p | par: %p | {<left> 0 | <right> 0}}\", rank = %d, fillcolor = " BRIGHT_GREEN ", color = darkgreen]\n",   node, Oper_info_arr[ D_OPER(node) ].name,  node, PARENT(node), node_rank);
        } else if ( RIGHT(node) == NULL && LEFT(node) != NULL) {
            fprintf(output_file, "\tnode_%d [label = \" { type: OPER | val: %s | ptr: %p | par: %p | {<left> %p | <right> 0}}\", rank = %d, fillcolor = " BRIGHT_GREEN ", color = darkgreen]\n",   node, Oper_info_arr[ D_OPER(node) ].name, node, PARENT(node), LEFT(node), node_rank);
        } else {
            fprintf(output_file, "\tnode_%d [label = \" { type: OPER | val: %s | ptr: %p | par: %p | {<left> %p | <right> %p}}\", rank = %d, fillcolor = " BRIGHT_GREEN ", color = darkgreen]\n", node, Oper_info_arr[ D_OPER(node) ].name,  node, PARENT(node), LEFT(node), RIGHT(node), node_rank);
        }
        break;
    
    case TYPE_NUM:
        if ( Is_Leaf_Node( (TreeNode_t*) node) == IS_LEAF ) {
            fprintf(output_file, "\tnode_%d [label = \" { type: NUM | val: %lg | ptr: %p | par: %p | {<left> 0 | <right> 0}}\", rank = %d, fillcolor = " BRIGHT_BLUE ", color = darkblue]\n",   node, D_NUM(node), node, PARENT(node), node_rank);
        } else {
            fprintf(output_file, "\tnode_%d [label = \" { type: NUM | val: %lg | ptr: %p | par: %p | {<left> %p | <right> %p}}\", rank = %d, fillcolor = " BRIGHT_BLUE ", color = darkblue]\n", node, D_NUM(node), node, PARENT(node), LEFT(node), RIGHT(node), node_rank);
        }
        break;
    
    case TYPE_VAR:
        if ( Is_Leaf_Node( (TreeNode_t*) node) == IS_LEAF ) {
            
            fprintf(output_file, "\tnode_%d [label = \" { type: VAR | val: %lg ('%s') | ptr: %p | par: %p | {<left> 0 | <right> 0}}\", rank = %d, fillcolor = " PASTEL_PINK ", color = " DARK_PINK "]\n",   node, D_VAR_VAL(node), D_VAR_NAME(node), node, PARENT(node), node_rank);
        } else {
            fprintf(output_file, "\tnode_%d [label = \" { type: VAR | val: %lg ('%s') | ptr: %p | par: %p | {<left> %p | <right> %p}}\", rank = %d, fillcolor = " PASTEL_PINK ", color = " DARK_PINK "]\n", node, D_VAR_VAL(node), D_VAR_NAME(node), node, LEFT(node), RIGHT(node), PARENT(node), node_rank);
        }
        break;

    default:
        break;
    }

    if (node->left) {
        fprintf(output_file, "\tnode_%d: <left> -> node_%d [dir = both]\n", node, node->left);
    } if (node->right) {
        fprintf(output_file, "\tnode_%d: <right> -> node_%d [dir = both]\n", node, node->right);
    }
    
    --node_rank;
    return END_WITH_SUC;
}

TreeErr_t Dump_Node_to_HTML(const TreeNode_t* node, const char* image_file_name, const char* dump_info) {
    assert(node);

    fprintf(Logfile, "<pre>\n");
    fprintf(Logfile, "\t<h2> Dump of tree (%s): </h2>\n", dump_info);
    fprintf(Logfile, "\t<h2> <span style = \"color: blue;\"> No critical errors </span></h2>\n");

    fprintf(Logfile, "\n<h3>Image:</h3>\n");
    fprintf(Logfile, "\t<img src = %s width = \"600\" height = \"600\">\n\n", image_file_name);

    fprintf(Logfile, "</pre>");

    return END_WITH_SUC;
}

TreeErr_t Dump_disk_buffer_html (char* disk_buffer, size_t cur_pos, size_t size_of_file) {
    assert(disk_buffer);

    fprintf(Logfile, "<h1>Dump of disk_buffer</h1>\n");

    fprintf(Logfile, "<span style = \"color: grey;\">");

    for (size_t pos = 0; pos < cur_pos; pos++)
        fprintf(Logfile, "%c", disk_buffer[pos]);

    fprintf(Logfile, "</span>");

    fprintf(Logfile, "<span style = \"color: orange;\">%d</span>", disk_buffer[cur_pos]);

    fprintf(Logfile, "<span style = \"color: blue;\">");
    
    for (size_t pos = cur_pos + 1; pos < size_of_file; pos++)
        fprintf(Logfile, "%c", disk_buffer[pos]);

    fprintf(Logfile, "</span>");

    fprintf(Logfile, "</h1>\n");

    return END_WITH_SUC;
}

TreeErr_t Dump_disk_buffer (char* disk_buffer, size_t cur_pos, size_t size_of_file) {
    assert(disk_buffer);

    fprintf(stdout, "\"");

    for (size_t pos = 0; pos < cur_pos; pos++) {
        if (disk_buffer[pos] == '\0') fprintf(stdout, T_RED "0" T_RESET);
        else                          fprintf(stdout, T_GREY "%c" T_RESET, disk_buffer[pos]);
    }

    if (disk_buffer[cur_pos] == '\0') fprintf(stdout, T_RED "0" T_RESET);
    else                          fprintf(stdout, T_BG_YELLOW "%c" T_BG_RESET, disk_buffer[cur_pos]);
    
    for (size_t pos = cur_pos + 1; pos < size_of_file; pos++) {
        if (disk_buffer[pos] == '\0') fprintf(stdout, T_RED "0" T_RESET);
        else                          fprintf(stdout, T_BRIGHT_BLUE "%c" T_RESET, disk_buffer[pos]);
    }

    fprintf(stdout, "\"\n");

    return END_WITH_SUC;
}

TreeErr_t Dump_Tree_to_LaTeX(TreeNode_t* tree_root) {
    assert(tree_root);

    PRINTF_LOG("\\documentclass{article}\n");
    PRINTF_LOG("\\usepackage{amsmath}\n");
    PRINTF_LOG("\\begin{document}\n");

    PRINTF_LOG("\\newline \\left(");
    Dump_Node_to_LaTeX(tree_root);
    PRINTF_LOG("\\right) $\n");

    PRINTF_LOG("\n\\end{document}\n");

    return END_WITH_SUC;
}

TreeErr_t Dump_Dif_Process_to_LaTeX(TreeNode_t* func_node, TreeNode_t* dif_node, const char* var) {
    assert(func_node);
    assert(dif_node);

    PRINTF_LOG("\\newline$ \\frac{d}{d%s} \\left(", var);
    Dump_Node_to_LaTeX(func_node);
    PRINTF_LOG("\\right)");
    PRINTF_LOG(" = ");
    Dump_Node_to_LaTeX(dif_node);
    PRINTF_LOG("$\\newline\n");

    return END_WITH_SUC;
}

#define PRINT_BIN_OPER(symbol)          \
    Put_Brackets_If_Need(node, OPEN);   \
    Dump_Node_to_LaTeX( LEFT(node)  );  \
    PRINTF_LOG(symbol);           \
    Dump_Node_to_LaTeX( RIGHT(node) );  \
    Put_Brackets_If_Need(node, CLOSE);  

#define PRINT_UNARY_OPER(symbol)        \
    PRINTF_LOG(symbol);           \
    PRINTF_LOG("\\left(");        \
    Dump_Node_to_LaTeX( LEFT(node)  );  \
    PRINTF_LOG("\\right)");

TreeErr_t Dump_Node_to_LaTeX(TreeNode_t* node) {
    assert(node);

    switch ( TYPE(node) )
    {
    case TYPE_NUM:
        PRINTF_LOG("%lg", D_NUM(node));
        break;

    case TYPE_VAR:
        PRINTF_LOG("%s", D_VAR_NAME(node));
        break;
    
    case TYPE_OPER:
        switch ( D_OPER(node) )
        {

        case OP_ADD:   PRINT_BIN_OPER("+");             break;
        case OP_SUB:   PRINT_BIN_OPER("-");             break;
        case OP_MUL:   PRINT_BIN_OPER(" \\cdot ");      break;

        case OP_DIV:
            PRINTF_LOG("\\frac{");
            Dump_Node_to_LaTeX( LEFT(node)  );
            PRINTF_LOG("}{");
            Dump_Node_to_LaTeX( RIGHT(node) );
            PRINTF_LOG("}");
            break;

        case OP_LOG:
            PRINTF_LOG("\\log_{");
            Dump_Node_to_LaTeX( LEFT(node)  );
            PRINTF_LOG("}\\left(");
            Dump_Node_to_LaTeX( RIGHT(node) );
            PRINTF_LOG("}\\right)");
            break;

        case OP_POW:
            PRINTF_LOG("{");
            PRINT_BIN_OPER("}^{");
            PRINTF_LOG("}");
            break;

        case OP_SQRT:  PRINT_UNARY_OPER("\\sqrt");      break;

        case OP_SIN:   PRINT_UNARY_OPER("\\sin");       break;
        case OP_COS:   PRINT_UNARY_OPER("\\cos");       break;
        case OP_TAN:   PRINT_UNARY_OPER("\\tan");       break;        
        case OP_COT:   PRINT_UNARY_OPER("\\cot");       break;

        case OP_ASIN:  PRINT_UNARY_OPER("\\arcsin");    break;
        case OP_ACOS:  PRINT_UNARY_OPER("\\arccos");    break;
        case OP_ATAN:  PRINT_UNARY_OPER("\\arctan");    break;        
        case OP_ACOT:  PRINT_UNARY_OPER("\\arccot");    break;

        case OP_SINH:  PRINT_UNARY_OPER("\\sinh");      break;
        case OP_COSH:  PRINT_UNARY_OPER("\\cosh");      break;
        case OP_TANH:  PRINT_UNARY_OPER("\\tanh");      break;        
        case OP_COTH:  PRINT_UNARY_OPER("\\coth");      break;

        case OP_EXP:   
            PRINT_UNARY_OPER("e^{"); 
            PRINTF_LOG("}");
            break;

        case OP_LN:   PRINT_UNARY_OPER("\\ln");         break;

        default:
            break;
        }

    default:
        break;
    }

    return END_WITH_SUC;
}

#undef PRINT_BIN_OPER
#undef PRINT_UNARY_OPER

Bools Put_Brackets_If_Need(TreeNode_t* node, Brackets type) {
    assert(node);

    if ( If_need_Brackets(node) ) 
    {

        if (type == OPEN)   PRINTF_LOG("(");
        if (type == CLOSE)  PRINTF_LOG(")");

        return TRUE;
    }

    return FALSE;
}

Bools If_need_Brackets(TreeNode_t* node) {
    assert(node);

    if ( ! PARENT(node) )
        return FALSE;

    if ( TYPE(node) != TYPE_OPER )
        return FALSE;

    if ( D_OPER( PARENT(node) ) == OP_DIV)
        return FALSE;

    if ( D_OPER(node) == OP_MUL && 
       ( Compare_Son_with_Num(node, SON_L, 0, LESS) || Compare_Son_with_Num(node, SON_R, 0, LESS) ) )
       return TRUE;

    if ( PRIO( PARENT(node) ) > PRIO(node) )
        return TRUE;

    return FALSE;
}

#undef PRINTF_LOG