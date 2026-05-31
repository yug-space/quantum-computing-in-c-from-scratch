#ifndef GATES_H
#define GATES_H

#include "quantum.h"

typedef struct {
    Complex m[2][2];
} Gate;

Gate gate_H(void);
Gate gate_X(void);
Gate gate_Z(void);
Gate gate_T(void);
Gate gate_Tdg(void);

void apply_gate(QReg *q, Gate g, int target);
void apply_controlled(QReg *q, Gate g, int control, int target);

#endif
