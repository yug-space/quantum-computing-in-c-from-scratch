#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "quantum.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void qreg_init(QReg *q, int n) {
    if (n < 1 || n > MAX_QUBITS) {
        fprintf(stderr, "qreg_init: qubit count must be 1..%d\n", MAX_QUBITS);
        exit(1);
    }

    q->n = n;
    q->dim = (size_t)1 << n;
    q->amp = (Complex *)calloc(q->dim, sizeof(Complex));
    if (!q->amp) {
        perror("calloc");
        exit(1);
    }

    q->amp[0] = c_make(1.0, 0.0);
}

void qreg_free(QReg *q) {
    free(q->amp);
    q->amp = NULL;
    q->n = 0;
    q->dim = 0;
}

double qreg_total_probability(const QReg *q) {
    double total = 0.0;
    for (size_t i = 0; i < q->dim; i++) {
        total += c_prob(q->amp[i]);
    }
    return total;
}

static void bits(size_t v, int n, char *out) {
    for (int i = n - 1; i >= 0; i--) {
        out[n - 1 - i] = ((v >> i) & 1u) ? '1' : '0';
    }
    out[n] = '\0';
}

void qreg_draw(const QReg *q, const char *title) {
    static const char *arrow[8] = { "->", "/^", "|^", "^\\", "<-", "v/", "v|", "\\v" };
    char label[MAX_QUBITS + 1];

    if (title) {
        printf("  %s\n", title);
    }

    for (size_t i = 0; i < q->dim; i++) {
        double p = c_prob(q->amp[i]);
        double mag = sqrt(p);
        double theta = atan2(q->amp[i].im, q->amp[i].re);
        int idx = ((int)lround(theta / (M_PI / 4.0)) % 8 + 8) % 8;
        int bars = (int)lround(mag * 28.0);

        bits(i, q->n, label);
        printf("   |%s| %s ", label, (p < 1e-9) ? "  " : arrow[idx]);
        for (int b = 0; b < bars; b++) {
            printf("#");
        }
        printf("%*s %.3f\n", 28 - bars, "", p);
    }
}
