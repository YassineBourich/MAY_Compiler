#ifndef MAY_RISCV_H
#define MAY_RISCV_H

#include "../../ir/ir.h"
#include <stdio.h>

/**
 * Emit RV32IMF (RARS-compatible) RISC-V assembly from the quadruple IR
 * into the given output stream.
 * Returns 0 on success, non-zero on failure.
 */
int riscv_generate(const IRProgram *ir, const SemanticContext *sem, FILE *out);

#endif /* MAY_RISCV_H */
