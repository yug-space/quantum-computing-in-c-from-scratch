#ifndef QCOMPLEX_H
#define QCOMPLEX_H

typedef struct {
    double re;
    double im;
} Complex;

static inline Complex c_make(double re, double im) {
    Complex c = { re, im };
    return c;
}

static inline Complex c_add(Complex a, Complex b) {
    return c_make(a.re + b.re, a.im + b.im);
}

static inline Complex c_mul(Complex a, Complex b) {
    return c_make(a.re * b.re - a.im * b.im,
                  a.re * b.im + a.im * b.re);
}

static inline Complex c_scale(Complex a, double s) {
    return c_make(a.re * s, a.im * s);
}

static inline double c_prob(Complex a) {
    return a.re * a.re + a.im * a.im;
}

#endif
