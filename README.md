# Quantum Computing in C From Scratch

A tiny, exact quantum computer simulator in pure C. It models a register as a wall
of complex amplitudes: one clock hand for every possible answer.

The code demonstrates:

- superposition with a Hadamard gate
- entanglement with a Bell pair
- Grover search over three qubits, with terminal arrows showing interference
- teleportation of a phase-bearing state

No external libraries are used. The only link dependency is the standard math
library (`-lm`).

## Build

```sh
make
```

Or compile directly:

```sh
cc -std=c11 -Wall -Wextra -O2 -o qsim main.c qreg.c gates.c measure.c -lm
```

## Run

```sh
./qsim
```

Example Grover frame:

```text
  after iteration 1
   |000| -> #####                        0.031
   |001| -> #####                        0.031
   |010| -> #####                        0.031
   |011| -> #####                        0.031
   |100| -> #####                        0.031
   |101| -> #########################    0.781
   |110| -> #####                        0.031
   |111| -> #####                        0.031
```

## Test

```sh
make test
make test-100
```

`make test-100` runs the C test harness against 100 deterministic seeds. It
checks normalization, Bell-pair probabilities, Grover amplification, measurement
collapse, and teleportation reconstruction.

## Files

- `qcomplex.h`: complex-number clock hands
- `quantum.h`, `qreg.c`: quantum register storage and terminal visualizer
- `gates.h`, `gates.c`: H, X, Z, T, T dagger, and controlled gates
- `measure.h`, `measure.c`: qubit and full-register measurement
- `main.c`: four narrated demos
- `test_qsim.c`: automated checks

## Limits

This is an exact state-vector simulator. Every added qubit doubles memory and
runtime, so it is for learning and small circuits, not large-scale simulation.
