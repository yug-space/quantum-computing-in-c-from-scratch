#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "gates.h"
#include "measure.h"
#include "quantum.h"

static void H(QReg *q, int t) { apply_gate(q, gate_H(), t); }
static void X(QReg *q, int t) { apply_gate(q, gate_X(), t); }
static void Z(QReg *q, int t) { apply_gate(q, gate_Z(), t); }
static void T(QReg *q, int t) { apply_gate(q, gate_T(), t); }
static void Tdg(QReg *q, int t) { apply_gate(q, gate_Tdg(), t); }
static void CNOT(QReg *q, int c, int t) { apply_controlled(q, gate_X(), c, t); }

static void oracle_flip(QReg *q, size_t marked) {
    q->amp[marked] = c_scale(q->amp[marked], -1.0);
}

static void diffusion(QReg *q) {
    Complex mean = c_make(0.0, 0.0);

    for (size_t i = 0; i < q->dim; i++) {
        mean = c_add(mean, q->amp[i]);
    }
    mean = c_scale(mean, 1.0 / (double)q->dim);

    for (size_t i = 0; i < q->dim; i++) {
        q->amp[i] = c_make(2.0 * mean.re - q->amp[i].re,
                           2.0 * mean.im - q->amp[i].im);
    }
}

int main(void) {
    srand((unsigned)time(NULL));
    printf("=== QUANTUM COMPUTER SIMULATOR : The Hall of Clocks ===\n\n");

    printf("ACT I -- superposition is born\n");
    {
        QReg q;
        qreg_init(&q, 1);
        qreg_draw(&q, "start: one definite answer");
        H(&q, 0);
        qreg_draw(&q, "after H: two equal hands");
        qreg_free(&q);
    }
    printf("\n");

    printf("ACT II -- entanglement (the Bell pair)\n");
    {
        QReg q;
        qreg_init(&q, 2);
        H(&q, 0);
        CNOT(&q, 0, 1);
        qreg_draw(&q, "only 00 and 11 survive");
        qreg_free(&q);
    }

    int c[4] = { 0 };
    for (int s = 0; s < 1000; s++) {
        QReg q;
        qreg_init(&q, 2);
        H(&q, 0);
        CNOT(&q, 0, 1);
        c[measure_all(&q)]++;
        qreg_free(&q);
    }
    printf("   1000 shots: 00=%d 01=%d 10=%d 11=%d  (01 and 10 never happen)\n\n",
           c[0], c[1], c[2], c[3]);

    printf("ACT III -- Grover search over 3 qubits, hunting |101| (=5)\n");
    size_t marked = 5;
    {
        QReg q;
        qreg_init(&q, 3);
        H(&q, 0);
        H(&q, 1);
        H(&q, 2);
        qreg_draw(&q, "step 0: all 8 answers equal");

        for (int it = 1; it <= 2; it++) {
            oracle_flip(&q, marked);
            diffusion(&q);
            char title[48];
            snprintf(title, sizeof title, "after iteration %d", it);
            qreg_draw(&q, title);
        }
        qreg_free(&q);
    }

    int hits = 0;
    for (int s = 0; s < 1000; s++) {
        QReg q;
        qreg_init(&q, 3);
        H(&q, 0);
        H(&q, 1);
        H(&q, 2);
        for (int it = 0; it < 2; it++) {
            oracle_flip(&q, marked);
            diffusion(&q);
        }
        if (measure_all(&q) == marked) {
            hits++;
        }
        qreg_free(&q);
    }
    printf("   found |101| in %d/1000 shots\n\n", hits);

    printf("ACT IV -- teleportation (q0 --> q2, no qubit travels)\n");
    int wrong = 0;
    for (int s = 0; s < 1000; s++) {
        QReg q;
        qreg_init(&q, 3);

        H(&q, 0);
        T(&q, 0);
        H(&q, 1);
        CNOT(&q, 1, 2);
        CNOT(&q, 0, 1);
        H(&q, 0);

        int b1 = measure_qubit(&q, 0);
        int b0 = measure_qubit(&q, 1);

        if (b0) {
            X(&q, 2);
        }
        if (b1) {
            Z(&q, 2);
        }

        Tdg(&q, 2);
        H(&q, 2);
        if (measure_qubit(&q, 2) != 0) {
            wrong++;
        }
        qreg_free(&q);
    }
    printf("   reconstructed on q2 in %d/1000 runs %s\n",
           1000 - wrong, wrong == 0 ? "(exact -- phase and all)" : "");

    return 0;
}
