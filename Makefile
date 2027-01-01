CC ?= cc
CFLAGS ?= -O1 -g
FLAGS = -std=c11 -Wall -Wextra -Wshadow -Wconversion $(CFLAGS)
CODE = $(wildcard src/*/*.c test/*.c)
HEADERS = $(wildcard src/*/*.h test/*.h)

.PHONY: test clean

# Run every test. Trellis reads the results.
test: build/tests
	./build/tests build/results.xml

build/tests: $(CODE) $(HEADERS)
	@mkdir -p build
	$(CC) $(FLAGS) -o $@ $(CODE) -lm

clean:
	rm -rf build
