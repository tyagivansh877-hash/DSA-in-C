CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic -O2
.PHONY: test clean
test: build/test_dsa
	./build/test_dsa
build/test_dsa: src/dsa.c tests/test_dsa.c include/dsa.h
	mkdir -p build
	$(CC) $(CFLAGS) -Iinclude src/dsa.c tests/test_dsa.c -o $@
clean:
	rm -rf build
