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
#include "document.h"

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

Tree_t* Create_Derivated_Tree_Doc(Tree_t* tree, const char* var, double point, double range_x, double range_y) {
    assert(tree);
    assert(var);
    assert( ! isnan(point));
    
    const int TAYLOR_ORDER = 5;

    const char* postfix = "_{0}";
    SAFE_CALLOC(point_name, strlen(var) + strlen(postfix) + 1, char);
    strcpy(point_name, var);
    point_name = strcat(point_name, postfix);

    //------------------------------------------------------------------------------------------------------------------------------------------

    PRINTF_LOG("\\documentclass{article}\n");
    PRINTF_LOG("\\usepackage{amsmath}\n\\usepackage[T2A]{fontenc}\n\\usepackage[utf8]{inputenc}\n\\usepackage[russian]{babel}\n\\usepackage{graphicx}\n");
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

    PRINTF_LOG("\\section{Найдем производную функции}\n\\[\n f(%s) = ", var); Graphic_Dump_Tree(ROOT(tree), "in document 66"); fflush(Logfile);
    Dump_Node_to_LaTeX( ROOT(tree) );
    PRINTF_LOG("\n\\]\n");

    PRINTF_LOG("\nВнимательный читатель сразу заметит, что производная данной функции есть ни что иное, как \n$ \\frac{d}{d%s} f(%s) =", var, var);
    TreeNode_t* temp_dif_tree = Derivation_func(ROOT(tree), var, NOT_PRINT);
    Dump_Node_to_LaTeX(temp_dif_tree);
    PRINTF_LOG("$\n");

    PRINTF_LOG("Однако, для людей, неуверенно владеющих основами математического анализа, приведем подробное решение.\n");
    Tree_t* Derivated_tree = Create_Derivated_Tree(tree, var, PRINT);
    Graphic_Dump_Tree( ROOT(Derivated_tree), "Derivated tree");

    //------------------------------------------------------------------------------------------------------------------------------------------

    PRINTF_LOG("\\section{Вычислим значение производной в точке $%s$}\n", point_name);

    PRINTF_LOG("\nЗначение столь тревиального выражение без труда можно сосчитать в уме, что и предлагается сделать любопытному читателю в качестве несложного упражнения.\n\n");

    PRINTF_LOG("\\[\n\\frac{d}{d%s} f(%s) = \n", var, var);
    Dump_Node_to_LaTeX( ROOT(Derivated_tree) );
    PRINTF_LOG(", \\text{ где }%s = %lg\n\\]\n\n", point_name, point);

    PRINTF_LOG("\n\nЗначение производной в точке равно %lg\n", Calculate_Tree(ROOT(Derivated_tree), var, point) );

    //------------------------------------------------------------------------------------------------------------------------------------------

    PRINTF_LOG("\\section{Разложим функцию в ряд Тейлора в окрестности точки $%s$}\n", point_name);

    PRINTF_LOG("\nПозволим себе вольность опустить долгие математические выкладки, и сразу перейдем к сути.\n\n");

    TreeNode_t* Taylor_tree = Taylor_Series_Expansion( ROOT(tree), var, point, TAYLOR_ORDER);

    PRINTF_LOG("\n$\n f(%s) = \n", var);
    Dump_Node_to_LaTeX(Taylor_tree);

    if ( Double_compare(point, 0) == EQUAL ) {
        PRINTF_LOG(" + o(%s^{%d}), \n\\text{ где } %s = %lg \n$\n", var, TAYLOR_ORDER, point_name, point);
    } else {
        PRINTF_LOG(" + o((%s - %lg)^{%d}), \n\\text{ где } %s = %lg\n$\n", var, point, TAYLOR_ORDER, point_name, point);
    }

    //------------------------------------------------------------------------------------------------------------------------------------------

    PRINTF_LOG("\\section{Построение графиков}\n");

    PRINTF_LOG("\nВ силу ограничений, накладываемых особенностями технологий печати литературы, " 
               "мы вынуждены использовать компьютерную графику для изображения графиков функций, что, разумеется, является оскорблением науки математического анализа, "
               "поэтому мы рекомендуем любознательному читателю построить те же графики самостоятельно, карандашом на миллиметровке, "
               "чтобы лучше усвоить данный навык и ощутить всю мощь развитого в этой статье математического аппарата.\n");

    PRINTF_LOG("\\begin{figure}\n\t\\centering\n\t\\includegraphics[width=1\\textwidth]{dump_files/plot_image.png}\n\t\\caption{График функции и ее производной}\n\t\\end{figure}");            
    Create_Plot_Func_and_Deriv(ROOT(tree), ROOT(Derivated_tree), Taylor_tree, var, point, range_x, range_y);

    //------------------------------------------------------------------------------------------------------------------------------------------

    PRINTF_LOG("\n\n\\section{Итоговый ответ}\n");

    PRINTF_LOG("\\[")
    Dump_Node_to_LaTeX( ROOT(tree) );
    PRINTF_LOG("\\]\n");

    PRINTF_LOG("\n\nПроизводная:\n$")
    Dump_Node_to_LaTeX(temp_dif_tree);
    PRINTF_LOG("$\n");

    PRINTF_LOG("\nРазложение в ряд:\n$")
    PRINTF_LOG("\nf(%s) = \n", var);
    Dump_Node_to_LaTeX(Taylor_tree);

    if ( Double_compare(point, 0) == EQUAL ) {
        PRINTF_LOG(" + o(%s^{%d}), \n\\text{ где } %s = %lg \n$\n", var, TAYLOR_ORDER, point_name, point);
    } else {
        PRINTF_LOG(" + o((%s - %lg)^{%d}), \n\\text{ где } %s = %lg\n$\n", var, point, TAYLOR_ORDER, point_name, point);
    }

    PRINTF_LOG("\n\\end{document}\n");    

    fclose(Tex_Log);
    system("pdflatex LaTeX.tex");

    
    Node_Dtor(temp_dif_tree);
    Node_Dtor(Taylor_tree);
    free(point_name);

    return Derivated_tree;    
}
