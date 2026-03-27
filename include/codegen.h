#ifndef CODEGEN_H
#define CODEGEN_H

#include "common.h"

int generate_instructions(IRNode *ir, int ir_count, Instruction *insts);
void print_Instructions(Instruction *insts, int count);

#endif