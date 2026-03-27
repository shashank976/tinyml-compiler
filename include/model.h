#ifndef MODEL_H
#define MODEL_H

#include "common.h"

static float* find_entry(const char* name);
static void parse_entry(const char* line, const char* keyword);
int build_model(Layer *model, const char *filename);
void print_model(Layer *model, int model_size);

#endif