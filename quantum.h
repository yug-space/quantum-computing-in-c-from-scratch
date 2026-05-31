#ifndef QUANTUM_H
#define QUANTUM_H

#include <stddef.h>
#include "qcomplex.h"

#define MAX_QUBITS 16

typedef struct {
    int n;
    size_t dim;
    Complex *amp;
} QReg;

void qreg_init(QReg *q, int n);
void qreg_free(QReg *q);
void qreg_draw(const QReg *q, const char *title);
double qreg_total_probability(const QReg *q);

#endif
