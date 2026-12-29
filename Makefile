CC ?= cc
CFLAGS ?= -O1 -g
FLAGS = -std=c11 -Wall -Wextra -Wshadow -Wconversion $(CFLAGS)
ROBOT = $(wildcard src/*/*.c) sim/world.c
HEADERS = $(wildcard src/*/*.h sim/*.h test/*.h)

.PHONY: run test clean

# Watch the robot drive.
run: build/robot
	./build/robot

# Run every test. Trellis reads the results.
test: build/tests
	./build/tests build/results.xml

build/robot: $(ROBOT) sim/main.c $(HEADERS)
	@mkdir -p build
	$(CC) $(FLAGS) -o $@ $(ROBOT) sim/main.c -lm

build/tests: $(ROBOT) $(wildcard test/*.c) $(HEADERS)
	@mkdir -p build
	$(CC) $(FLAGS) -o $@ $(ROBOT) $(wildcard test/*.c) -lm

clean:
	rm -rf build
