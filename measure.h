#ifndef MEASURE_H
#define MEASURE_H

#include "quantum.h"

int measure_qubit(QReg *q, int target);
size_t measure_all(QReg *q);

#endif
