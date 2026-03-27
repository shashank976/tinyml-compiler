#include <stdio.h>

#include "common.h"
#include "math_ops.h"

void run_program(Instruction* insts, int inst_count, float* input, int input_size) {
  float current_data[100];
  float temp_data[100];
  int rows = 1;
  int cols = input_size;

  for (int i = 0; i < inst_count; i++) {
    switch (insts[i].type) {
      case INST_LOAD:
        // copy input to current_data
        for (int j = 0; j < input_size; j++) {
          current_data[j] = input[j];
        }
        break;

      case INST_MATMUL:
        matmul(current_data, insts[i].weights, temp_data, rows, cols, cols, insts[i].out_size);

        // copy temp to current
        for (int j = 0; j < insts[i].out_size; j++) {
          current_data[j] = temp_data[j];
        }

        cols = insts[i].out_size;
        break;

      case INST_ADD:
        add_bias(current_data, insts[i].bias, rows, cols);
        break;

      case INST_RELU:
        relu(current_data, rows * cols);
        break;

      case INST_LINEAR:
        matmul(current_data, insts[i].weights, temp_data, rows, cols, cols, insts[i].out_size);
        // copy temp to current
        for (int j = 0; j < insts[i].out_size; j++) {
          current_data[j] = temp_data[j];
        }
        cols = insts[i].out_size;
        add_bias(current_data, insts[i].bias, rows, cols);
        break;
      case INST_SIGMOID:
        sigmoid(current_data, rows*cols);
        break;
      case INST_SOFTMAX:
        softmax(current_data, rows*cols);
        break;
      case INST_FLATTEN:
        flatten(current_data, rows,cols,&cols);
        break;
      case INST_STORE:
        printf("Output:\n");
        for (int j = 0; j < cols; j++) {
          printf("%f ", current_data[j]);
        }
        printf("\n");
        break;

      default:
        printf("UNKNOWN\n");
    }
  }
}