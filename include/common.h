#ifndef COMMON_H
#define COMMON_H

typedef enum {
    LAYER_DENSE,
    LAYER_RELU,
    LAYER_SIGMOID,
    LAYER_SOFTMAX,
    LAYER_FLATTEN
} LayerType;

typedef struct {
    LayerType type;
    float *weights;
    float *bias;
    int in_size;
    int out_size;
} Layer;

typedef enum {
    OP_ADD,
    OP_MATMUL,
    OP_RELU,
    OP_LINEAR,
    OP_SIGMOID,
    OP_SOFTMAX,
    OP_FLATTEN
} OpType;

typedef struct {
    OpType type;
    float *weights;
    float *bias;
    int in_size;
    int out_size;
} IRNode;

typedef enum {
    INST_LOAD,
    INST_MATMUL,
    INST_ADD,
    INST_RELU,
    INST_STORE,
    INST_LINEAR,
    INST_SIGMOID,
    INST_SOFTMAX,
    INST_FLATTEN
} InstType;

typedef struct {
    InstType type;
    float *weights;
    float *bias;
    int in_size;
    int out_size;
} Instruction;

typedef struct {
    char name[16];
    float *data;
    int size;
} WeightEntry;

#endif