CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic -O2
.PHONY: test clean app sanitize
test: build/test_dsa build/test_advanced build/test_extensions build/test_toolkit build/dsa_toolkit
	./build/test_dsa
	./build/test_advanced
	./build/test_extensions
	./build/test_toolkit
	./build/dsa_toolkit route
	./build/dsa_toolkit visualize
	./build/dsa_toolkit benchmark 100
build/test_dsa: src/dsa.c tests/test_dsa.c include/dsa.h
	mkdir -p build
	$(CC) $(CFLAGS) -Iinclude src/dsa.c tests/test_dsa.c -o $@
build/test_advanced: src/advanced.c tests/test_advanced.c include/advanced.h
	mkdir -p build
	$(CC) $(CFLAGS) -Iinclude src/advanced.c tests/test_advanced.c -o $@
build/test_extensions: src/extensions.c src/advanced.c tests/test_extensions.c include/extensions.h include/advanced.h
	mkdir -p build
	$(CC) $(CFLAGS) -Iinclude src/extensions.c src/advanced.c tests/test_extensions.c -o $@
app: build/dsa_toolkit
build/test_toolkit: src/toolkit.c tests/test_toolkit.c include/toolkit.h
	mkdir -p build
	$(CC) $(CFLAGS) -Iinclude src/toolkit.c tests/test_toolkit.c -o $@
build/dsa_toolkit: app/main.c src/toolkit.c src/dsa.c src/advanced.c include/toolkit.h include/dsa.h include/advanced.h
	mkdir -p build
	$(CC) $(CFLAGS) -Iinclude app/main.c src/toolkit.c src/dsa.c src/advanced.c -o $@
sanitize:
	$(MAKE) clean
	$(MAKE) test CFLAGS='-std=c11 -Wall -Wextra -Werror -pedantic -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer'
clean:
	rm -rf build
