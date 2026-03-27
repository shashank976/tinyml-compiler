#include "common.h"

int optimize(IRNode* ir, int ir_count) {
  int write = 0;
  int read = 0;
  while (read < ir_count) {
    if (read < ir_count - 1 && ir[read].type == OP_MATMUL && ir[read + 1].type == OP_ADD) {
      ir[write].bias = ir[read + 1].bias;
      ir[write].weights = ir[read].weights;
      ir[write].in_size = ir[read].in_size;
      ir[write].out_size = ir[read].out_size;
      ir[write].type = OP_LINEAR;
      write++;
      read += 2;
    } else {
      ir[write++] = ir[read++];
    }
  }
  return write;
}

int eliminate_redundant(IRNode* ir, int ir_count) {
  int write = 0;
  int read = 0;
  while (read < ir_count) {
    if ((read < ir_count - 1 && ir[read].type == OP_RELU && ir[read + 1].type == OP_RELU) ||
        (read < ir_count - 1 && ir[read].type == OP_SIGMOID && ir[read + 1].type == OP_RELU)) {
      ir[write++] = ir[read++];
      read++;
    } else {
      ir[write++] = ir[read++];
    }
  }

  return write;
}