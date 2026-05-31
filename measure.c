#include <math.h>
#include <stdlib.h>

#include "measure.h"

static double frand(void) {
    return (double)rand() / ((double)RAND_MAX + 1.0);
}

int measure_qubit(QReg *q, int target) {
    size_t bit = (size_t)1 << target;
    double p1 = 0.0;

    for (size_t i = 0; i < q->dim; i++) {
        if (i & bit) {
            p1 += c_prob(q->amp[i]);
        }
    }

    int outcome = (frand() < p1) ? 1 : 0;
    double norm = outcome ? p1 : (1.0 - p1);
    double scale = (norm > 1e-12) ? 1.0 / sqrt(norm) : 0.0;

    for (size_t i = 0; i < q->dim; i++) {
        int set = (i & bit) ? 1 : 0;
        q->amp[i] = (set != outcome) ? c_make(0.0, 0.0) : c_scale(q->amp[i], scale);
    }

    return outcome;
}

size_t measure_all(QReg *q) {
    double r = frand();
    double cum = 0.0;
    size_t out = q->dim - 1;

    for (size_t i = 0; i < q->dim; i++) {
        cum += c_prob(q->amp[i]);
        if (r < cum) {
            out = i;
            break;
        }
    }

    for (size_t i = 0; i < q->dim; i++) {
        q->amp[i] = c_make(0.0, 0.0);
    }
    q->amp[out] = c_make(1.0, 0.0);

    return out;
}
