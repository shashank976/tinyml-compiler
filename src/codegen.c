#include <stdio.h>

#include "common.h"
int generate_instructions(IRNode* ir, int ir_count, Instruction* insts) {
  int count = 0;
  insts[0].type = INST_LOAD;
  count++;
  for (int i = 0; i < ir_count; i++) {
    switch (ir[i].type) {
      case OP_RELU:
        insts[count].type = INST_RELU;
        insts[count].weights = NULL;
        insts[count].bias = NULL;
        insts[count].in_size = ir[i].in_size;
        insts[count].out_size = ir[i].out_size;
        count++;
        break;
      case OP_ADD:
        insts[count].type = INST_ADD;
        insts[count].weights = NULL;
        insts[count].bias = ir[i].bias;
        insts[count].in_size = ir[i].in_size;
        insts[count].out_size = ir[i].out_size;
        count++;
        break;
      case OP_MATMUL:
        insts[count].type = INST_MATMUL;
        insts[count].weights = ir[i].weights;
        insts[count].bias = ir[i].bias;
        insts[count].in_size = ir[i].in_size;
        insts[count].out_size = ir[i].out_size;
        count++;
        break;
      case OP_LINEAR:
        insts[count].type     = INST_LINEAR;
        insts[count].weights  = ir[i].weights;
        insts[count].bias     = ir[i].bias;
        insts[count].in_size  = ir[i].in_size;
        insts[count].out_size = ir[i].out_size;
        count++;
        break;
      case OP_SIGMOID:
        insts[count].type = INST_SIGMOID;
        insts[count].weights = NULL;
        insts[count].bias = NULL;
        insts[count].in_size = ir[i].in_size;
        insts[count].out_size = ir[i].out_size;
        count++;
        break;
      case OP_SOFTMAX:
        insts[count].type = INST_SOFTMAX;
        insts[count].weights = NULL;
        insts[count].bias = NULL;
        insts[count].in_size = ir[i].in_size;
        insts[count].out_size = ir[i].out_size;
        count++;
        break;
      case OP_FLATTEN:
        insts[count].type = INST_FLATTEN;
        insts[count].weights = NULL;
        insts[count].bias = NULL;
        insts[count].in_size = ir[i].in_size;
        insts[count].out_size = ir[i].out_size;
        count++;
        break;
      default:
        break;
    }
  }
  insts[count].type = INST_STORE;
  count++;
  return count;
}

void print_Instructions(Instruction* insts, int count) {
  for (int i = 0; i < count; i++) {
    switch (insts[i].type) {
      case INST_STORE:
        printf("STORE\n");
        break;
      case INST_LOAD:
        printf("LOAD\n");
        break;
      case INST_ADD:
        printf("ADD\n");
        break;
      case INST_MATMUL:
        printf("MATMUL\n");
        break;
      case INST_RELU:
        printf("RELU\n");
        break;
      case INST_LINEAR:
        printf("LINEAR\n");
        break;
      case INST_SIGMOID:
        printf("SIGMOID\n");
        break;
      case INST_SOFTMAX:
        printf("SOFTMAX\n");
        break;
      case INST_FLATTEN:
        printf("FLATTEN\n");    
        break;
      default:
        printf("UNKNOWN\n");
    }
  }
}