#include <stdio.h>
#include <stdlib.h>

#include "gates.h"

#define INV_SQRT2 0.70710678118654752440

static void require_qubit(const QReg *q, int qubit, const char *name) {
    if (qubit < 0 || qubit >= q->n) {
        fprintf(stderr, "%s: qubit index %d out of range 0..%d\n",
                name, qubit, q->n - 1);
        exit(1);
    }
}

Gate gate_X(void) {
    Gate g = {{
        { { 0.0, 0.0 }, { 1.0, 0.0 } },
        { { 1.0, 0.0 }, { 0.0, 0.0 } }
    }};
    return g;
}

Gate gate_Z(void) {
    Gate g = {{
        { { 1.0, 0.0 }, { 0.0, 0.0 } },
        { { 0.0, 0.0 }, { -1.0, 0.0 } }
    }};
    return g;
}

Gate gate_H(void) {
    double s = INV_SQRT2;
    Gate g = {{
        { { s, 0.0 }, { s, 0.0 } },
        { { s, 0.0 }, { -s, 0.0 } }
    }};
    return g;
}

Gate gate_T(void) {
    double s = INV_SQRT2;
    Gate g = {{
        { { 1.0, 0.0 }, { 0.0, 0.0 } },
        { { 0.0, 0.0 }, { s, s } }
    }};
    return g;
}

Gate gate_Tdg(void) {
    double s = INV_SQRT2;
    Gate g = {{
        { { 1.0, 0.0 }, { 0.0, 0.0 } },
        { { 0.0, 0.0 }, { s, -s } }
    }};
    return g;
}

void apply_gate(QReg *q, Gate g, int target) {
    require_qubit(q, target, "apply_gate");
    size_t bit = (size_t)1 << target;

    for (size_t i = 0; i < q->dim; i++) {
        if (i & bit) {
            continue;
        }

        size_t j = i | bit;
        Complex a0 = q->amp[i];
        Complex a1 = q->amp[j];

        q->amp[i] = c_add(c_mul(g.m[0][0], a0), c_mul(g.m[0][1], a1));
        q->amp[j] = c_add(c_mul(g.m[1][0], a0), c_mul(g.m[1][1], a1));
    }
}

void apply_controlled(QReg *q, Gate g, int control, int target) {
    require_qubit(q, control, "apply_controlled");
    require_qubit(q, target, "apply_controlled");
    if (control == target) {
        fprintf(stderr, "apply_controlled: control and target must differ\n");
        exit(1);
    }

    size_t cbit = (size_t)1 << control;
    size_t tbit = (size_t)1 << target;

    for (size_t i = 0; i < q->dim; i++) {
        if (!(i & cbit) || (i & tbit)) {
            continue;
        }

        size_t j = i | tbit;
        Complex a0 = q->amp[i];
        Complex a1 = q->amp[j];

        q->amp[i] = c_add(c_mul(g.m[0][0], a0), c_mul(g.m[0][1], a1));
        q->amp[j] = c_add(c_mul(g.m[1][0], a0), c_mul(g.m[1][1], a1));
    }
}
