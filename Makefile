CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2
LDFLAGS ?= -lm

CORE = qreg.c gates.c measure.c

.PHONY: all clean test test-100

all: qsim qsim_test

qsim: main.c $(CORE) qcomplex.h quantum.h gates.h measure.h
	$(CC) $(CFLAGS) -o $@ main.c $(CORE) $(LDFLAGS)

qsim_test: test_qsim.c $(CORE) qcomplex.h quantum.h gates.h measure.h
	$(CC) $(CFLAGS) -o $@ test_qsim.c $(CORE) $(LDFLAGS)

test: qsim_test
	./qsim_test 1

test-100: qsim_test
	@for seed in $$(seq 1 100); do \
		./qsim_test $$seed >/dev/null || exit 1; \
	done
	@echo "qsim tests passed for 100 deterministic seeds"

clean:
	rm -f qsim qsim_test
