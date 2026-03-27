#include <stdio.h>

#include "common.h"

int build_ir(Layer* model, int model_size, IRNode* ir) {
  int count = 0;
  for (int i = 0; i < model_size; i++) {
    if (model[i].type == LAYER_DENSE) {
      ir[count].type = OP_MATMUL;
      ir[count].weights = model[i].weights;
      ir[count].bias = model[i].bias;
      ir[count].in_size = model[i].in_size;
      ir[count].out_size = model[i].out_size;
      count++;

      ir[count].type = OP_ADD;
      ir[count].weights = NULL;
      ir[count].bias = model[i].bias;
      ir[count].in_size = model[i].in_size;
      ir[count].out_size = model[i].out_size;
      count++;
    }

    if (model[i].type == LAYER_RELU) {
      ir[count].type = OP_RELU;
      ir[count].weights = NULL;
      ir[count].bias = NULL;
      ir[count].in_size = model[i].in_size;
      ir[count].out_size = model[i].out_size;
      count++;
    }

    if (model[i].type == LAYER_SIGMOID) {
      ir[count].type = OP_SIGMOID;
      ir[count].weights = NULL;
      ir[count].bias = NULL;
      ir[count].in_size = model[i].in_size;
      ir[count].out_size = model[i].out_size;
      count++;
    }

    if (model[i].type == LAYER_SOFTMAX) {
      ir[count].type = OP_SOFTMAX;
      ir[count].weights = NULL;
      ir[count].bias = NULL;
      ir[count].in_size = model[i].in_size;
      ir[count].out_size = model[i].out_size;
      count++;
    }

    if (model[i].type == LAYER_FLATTEN) {
      ir[count].type = OP_FLATTEN;
      ir[count].weights = NULL;
      ir[count].bias = NULL;
      ir[count].in_size = model[i].in_size;
      ir[count].out_size = model[i].out_size;
      count++;
    }
  }
  return count;
}

void print_ir(IRNode* ir, int count) {
  for (int i = 0; i < count; i++) {
    switch (ir[i].type) {
      case OP_ADD:
        printf("ADD\n");
        break;
      case OP_MATMUL:
        printf("MATMUL\n");
        break;
      case OP_RELU:
        printf("RELU\n");
        break;
      case OP_LINEAR:
        printf("LINEAR\n");
        break;
      case OP_SIGMOID:
        printf("SIGMOID\n");
        break;
      case OP_SOFTMAX:
        printf("SOFTMAX\n");
        break;
      case OP_FLATTEN:
        printf("FLATTEN\n");
        break;
      default:
        printf("UNKNOWN\n");
    }
  }
}