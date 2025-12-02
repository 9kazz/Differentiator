#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <stdio.h>

#include "Logfile.h"
#include "types.h"

Tree_t* Create_Derivated_Tree_Doc (Tree_t* tree, const char* var, double point, double range_x, double range_y);

#endif