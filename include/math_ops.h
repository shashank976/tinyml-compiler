#ifndef MATH_OPS_H
#define MATH_OPS_H

void relu(float *a, int size);
void matmul(float *a, float *b, float *res, int aRow, int aCol, int bRow, int bCol);
void add(float *a, float *b, int size);
void add_bias(float *a, float *bias, int rows, int cols);
void sigmoid(float *a, int size);
void softmax(float *a, int size);
void flatten(float *a, int rows, int cols, int *new_size);
#endif