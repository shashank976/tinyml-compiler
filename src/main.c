#include <stdio.h>

#include "codegen.h"
#include "common.h"
#include "ir.h"
#include "math_ops.h"
#include "model.h"
#include "optimizer.h"
#include "simulator.h"

int main() {
  // define model
  Layer model[10];
  int model_size = build_model(model, "model.txt");
  printf("<===Model===>\n");
  print_model(model, model_size);

  // build ir from model
  IRNode ir[64];
  int irCount = build_ir(model, model_size, ir);
  printf("<===IR===>\n");
  print_ir(ir, irCount);

  // optimize ir for instructions
  irCount = optimize(ir, irCount);
  irCount = eliminate_redundant(ir, irCount);

  // generate instructions from ir
  Instruction insts[66];
  int insts_count = generate_instructions(ir, irCount, insts);
  printf("<===Instructions===>\n");
  print_Instructions(insts, insts_count);

  // run with simulator
  float inputs[] = {1.0f, 2.0f};
  int inputSize = 2;
  printf("<=== Simulation ===>\n");
  run_program(insts, insts_count, inputs, inputSize);

  return 0;
}