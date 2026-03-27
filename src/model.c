#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"

static WeightEntry weightTable[20];
static int weightTableCount = 0;

static float* find_entry(const char* name) {
  for (int i = 0; i < weightTableCount; i++) {
    if (strcmp(weightTable[i].name, name) == 0) {
      return weightTable[i].data;
    }
  }
  return NULL;
}

static void parse_entry(const char* line, const char* keyword) {
  char name[16];
  sscanf(line, "%*s %s", name);

  float temp[100];
  int count = 0;
  char* ptr = line;

  ptr = strchr(ptr, ' ');
  ptr = strchr(ptr + 1, ' ');

  while (*ptr == ' ') ptr++;
  while (*ptr != '\n' && *ptr != '\0') {
    temp[count++] = strtof(ptr, &ptr);
  }

  weightTable[weightTableCount].data = malloc(count * sizeof(float));
  memcpy(weightTable[weightTableCount].data, temp, count * sizeof(float));
  strcpy(weightTable[weightTableCount].name, name);
  weightTable[weightTableCount].size = count;
  weightTableCount++;
}

int build_model(Layer* model, const char* filename) {
  FILE* f = fopen(filename, "r");
  if (!f) {
    printf("Could not open %s\n", filename);
    return 0;
  }
  char line[256];

  // first pass - weights and biases
  while (fgets(line, sizeof(line), f)) {
    if (strncmp(line, "WEIGHTS", 7) == 0 || strncmp(line, "BIAS", 4) == 0) {
      parse_entry(line, "");
    }
  }

  // second pass - layers
  rewind(f);
  int model_size = 0;
  int last_out = 0;

  while (fgets(line, sizeof(line), f)) {
    if (strncmp(line, "DENSE", 5) == 0) {
      char wname[16], bname[16];
      int in, out;
      sscanf(line, "DENSE %d %d %s %s", &in, &out, wname, bname);
      model[model_size].type = LAYER_DENSE;
      model[model_size].in_size = in;
      model[model_size].out_size = out;
      model[model_size].weights = find_entry(wname);
      model[model_size].bias = find_entry(bname);
      last_out = out;
      model_size++;
    } else if (strncmp(line, "RELU", 4) == 0) {
      model[model_size].type = LAYER_RELU;
      model[model_size].weights = NULL;
      model[model_size].bias = NULL;
      model[model_size].in_size = last_out;
      model[model_size].out_size = last_out;
      model_size++;
    } else if (strncmp(line, "SIGMOID", 7) == 0) {
      model[model_size].type = LAYER_SIGMOID;
      model[model_size].weights = NULL;
      model[model_size].bias = NULL;
      model[model_size].in_size = last_out;
      model[model_size].out_size = last_out;
      model_size++;
    } else if (strncmp(line, "SOFTMAX", 7) == 0) {
      model[model_size].type = LAYER_SOFTMAX;
      model[model_size].weights = NULL;
      model[model_size].bias = NULL;
      model[model_size].in_size = last_out;
      model[model_size].out_size = last_out;
      model_size++;
    } else if (strncmp(line, "FLATTEN", 7) == 0) {
      model[model_size].type = LAYER_FLATTEN;
      model[model_size].weights = NULL;
      model[model_size].bias = NULL;
      model[model_size].in_size = last_out;
      model[model_size].out_size = last_out;
      model_size++;
    }
  }

  fclose(f);
  return model_size;
}

void print_model(Layer* model, int modelSize) {
  for (int i = 0; i < modelSize; i++) {
    switch (model[i].type) {
      case LAYER_DENSE:
        printf("Layer %d: DENSE\n", i);
        break;
      case LAYER_RELU:
        printf("Layer %d: RELU\n", i);
        break;
      case LAYER_SIGMOID:
        printf("Layer %d: SIGMOID\n", i);
        break;
      case LAYER_SOFTMAX:
        printf("Layer %d: SOFTMAX\n", i);
        break;
      case LAYER_FLATTEN:
        printf("Layer %d: FLATTEN\n", i);
        break;
    }
    printf("  in_size: %d out_size: %d\n", model[i].in_size, model[i].out_size);
    if (model[i].weights != NULL) {
      printf("Weights: \n");
      for (int j = 0; j < model[i].in_size * model[i].out_size; j++) {
        printf("%f \n", model[i].weights[j]);
      }
    }

    if (model[i].bias != NULL) {
      printf("Bias: \n");
      for (int j = 0; j < model[i].out_size; j++) {
        printf("%f \n", model[i].bias[j]);
      }
    }
  }
}