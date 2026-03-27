#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include "common.h"

int optimize(IRNode *ir, int ir_count);
int eliminate_redundant(IRNode* ir, int ir_count);

#endif
