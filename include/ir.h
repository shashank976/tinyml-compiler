#ifndef IR_H
#define IR_H

#include "common.h"

int build_ir(Layer *model, int model_size, IRNode *ir);
void print_ir(IRNode *ir, int count);

#endif