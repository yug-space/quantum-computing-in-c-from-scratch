#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "gates.h"
#include "measure.h"
#include "quantum.h"

#define EPS 1e-9

static void H(QReg *q, int t) { apply_gate(q, gate_H(), t); }
static void X(QReg *q, int t) { apply_gate(q, gate_X(), t); }
static void Z(QReg *q, int t) { apply_gate(q, gate_Z(), t); }
static void T(QReg *q, int t) { apply_gate(q, gate_T(), t); }
static void Tdg(QReg *q, int t) { apply_gate(q, gate_Tdg(), t); }
static void CNOT(QReg *q, int c, int t) { apply_controlled(q, gate_X(), c, t); }

static int failures = 0;

static void check_close(const char *name, double got, double want, double eps) {
    if (fabs(got - want) > eps) {
        fprintf(stderr, "FAIL %-36s got %.12f want %.12f\n", name, got, want);
        failures++;
    }
}

static void check_int(const char *name, int got, int want) {
    if (got != want) {
        fprintf(stderr, "FAIL %-36s got %d want %d\n", name, got, want);
        failures++;
    }
}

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

static void test_superposition(void) {
    QReg q;
    qreg_init(&q, 1);
    H(&q, 0);

    check_close("H |0> gives p0", c_prob(q.amp[0]), 0.5, EPS);
    check_close("H |0> gives p1", c_prob(q.amp[1]), 0.5, EPS);
    check_close("H preserves norm", qreg_total_probability(&q), 1.0, EPS);

    qreg_free(&q);
}

static void test_bell_pair(void) {
    QReg q;
    qreg_init(&q, 2);
    H(&q, 0);
    CNOT(&q, 0, 1);

    check_close("Bell p00", c_prob(q.amp[0]), 0.5, EPS);
    check_close("Bell p01", c_prob(q.amp[1]), 0.0, EPS);
    check_close("Bell p10", c_prob(q.amp[2]), 0.0, EPS);
    check_close("Bell p11", c_prob(q.amp[3]), 0.5, EPS);
    check_close("Bell preserves norm", qreg_total_probability(&q), 1.0, EPS);

    qreg_free(&q);
}

static void test_grover_probabilities(void) {
    QReg q;
    size_t marked = 5;

    qreg_init(&q, 3);
    H(&q, 0);
    H(&q, 1);
    H(&q, 2);

    oracle_flip(&q, marked);
    diffusion(&q);
    check_close("Grover round 1 marked", c_prob(q.amp[marked]), 0.78125, EPS);

    oracle_flip(&q, marked);
    diffusion(&q);
    check_close("Grover round 2 marked", c_prob(q.amp[marked]), 0.9453125, EPS);
    check_close("Grover round 2 loser", c_prob(q.amp[0]), 0.0078125, EPS);
    check_close("Grover preserves norm", qreg_total_probability(&q), 1.0, EPS);

    qreg_free(&q);
}

static void test_measurement_collapse(unsigned seed) {
    srand(seed);

    QReg q;
    qreg_init(&q, 1);
    H(&q, 0);
    int outcome = measure_qubit(&q, 0);

    check_int("measurement returns 0 or 1", outcome == 0 || outcome == 1, 1);
    check_close("measurement collapse p outcome",
                c_prob(q.amp[outcome]), 1.0, EPS);
    check_close("measurement collapse p other",
                c_prob(q.amp[outcome ^ 1]), 0.0, EPS);
    check_close("measurement preserves norm", qreg_total_probability(&q), 1.0, EPS);

    qreg_free(&q);
}

static void test_teleportation(unsigned seed) {
    srand(seed);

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
        check_int("teleportation reconstructs q2", measure_qubit(&q, 2), 0);
        check_close("teleportation preserves norm", qreg_total_probability(&q), 1.0, EPS);
        qreg_free(&q);
    }
}

int main(int argc, char **argv) {
    unsigned seed = 1;
    if (argc > 1) {
        seed = (unsigned)strtoul(argv[1], NULL, 10);
    }

    test_superposition();
    test_bell_pair();
    test_grover_probabilities();
    test_measurement_collapse(seed);
    test_teleportation(seed);

    if (failures) {
        fprintf(stderr, "%d test failure(s)\n", failures);
        return 1;
    }

    printf("qsim tests passed (seed=%u)\n", seed);
    return 0;
}
