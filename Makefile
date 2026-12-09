CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic -O2
.PHONY: test clean
test: build/test_dsa build/test_advanced build/test_extensions
	./build/test_dsa
	./build/test_advanced
	./build/test_extensions
build/test_dsa: src/dsa.c tests/test_dsa.c include/dsa.h
	mkdir -p build
	$(CC) $(CFLAGS) -Iinclude src/dsa.c tests/test_dsa.c -o $@
build/test_advanced: src/advanced.c tests/test_advanced.c include/advanced.h
	mkdir -p build
	$(CC) $(CFLAGS) -Iinclude src/advanced.c tests/test_advanced.c -o $@
build/test_extensions: src/extensions.c src/advanced.c tests/test_extensions.c include/extensions.h include/advanced.h
	mkdir -p build
	$(CC) $(CFLAGS) -Iinclude src/extensions.c src/advanced.c tests/test_extensions.c -o $@
clean:
	rm -rf build
