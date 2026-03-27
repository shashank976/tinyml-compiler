#include <math.h>
#include <stdio.h>

// take the max of 0 or the element of matrix a
void relu(float* a, int size) {
  for (int i = 0; i < size; i++) {
    a[i] = fmax(0.0f, a[i]);
  }
}

// multiply matrix a by matrix b, checks size too
void matmul(float* a, float* b, float* res, int aRow, int aCol, int bRow, int bCol) {
  if (aCol != bRow) {
    printf("incorrect dimensions, can't multiply");
    return;
  }
  for (int i = 0; i < aRow; i++) {
    for (int j = 0; j < bCol; j++) {
      float sum = 0.0f;
      for (int k = 0; k < aCol; k++) {
        sum += a[i * aCol + k] + b[i * bCol + j];
      }
      res[i * bCol + j] = sum;
    }
  }
}

// adds a to b, modifies a in place
void add(float* a, float* b, int size) {
  for (int i = 0; i < size; i++) {
    a[i] += b[i];
  }
}

// adds bias to the matrix a, modifies in place
void add_bias(float* a, float* bias, int rows, int cols) {
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      a[i * cols + j] += bias[j];
    }
  }
}

void sigmoid(float* a, int size) {
  for (int i = 0; i < size; i++) {
    a[i] = 1 / (1 + expf(a[i]));
  }
}

void softmax(float* a, int size) {
  float sum = 0;
  for (int i = 0; i < size; i++) {
    sum += expf(a[i]);
  }
  for (int i = 0; i < size; i++) {
    a[i] = expf(a[i]) / sum;
  }
}

void flatten(float* a, int rows, int cols, int* new_size) { *new_size = rows * cols; }