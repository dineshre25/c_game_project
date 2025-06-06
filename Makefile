
############
# Makefile #
############

CC		:= gcc

CFLAGS		:= -Wall -Wextra -MMD
LDFLAGS		:= -L/usr/local/lib -L/usr/lib
LDLIBS		:= -lm -lcsfml-graphics -lcsfml-window -lcsfml-audio -lcsfml-system #-lcmocka
DOCREP		:= doc
BLDREP		:= build

SOURCES		:=
OBJECTS		:= core/debug.o view/display.o control/Camera.o view/renders.o core/Point.o core/Block.o core/Map.o core/Hitbox.o core/Coin.o control/Level.o core/Character.o core/Point.o core/Animation.o core/AnimationGroup.o view/menu.o
HEADERS		:=

OBJECTS_TEST := core/Point.o core/Hitbox.o core/Animation.o core/AnimationGroup.o core/Block.o core/Character.o core/Map.o control/Camera.o view/display.o view/renders.o

# Are declared as PHONY the following:
.PHONY: all clean


all: create_build_dir main_example main_example2 main_example3 main main_example4 main_example5


# Activates Debug
DEBUG:=no
ifeq ($(DEBUG),yes)
	CFLAGS+=-g -O0
endif


# Activates Testing
TEST:=no
ifeq ($(TEST),yes)
	CFLAGS+=-g -O0 -fprofile-arcs -ftest-coverage
	LDFLAGS += -fprofile-arcs -ftest-coverage
	LDLIBS += -lcmocka
all: main_test run_test
endif



launch:
	./build/main

run_example:
	./build/main_example

run_test:
	./build/main_test

create_build_dir:
	mkdir -p ./build
	
valgrnd : 
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --log-file=valgrind_report.txt ./build/main


# Linking
main: core/main.o $(OBJECTS)
	$(CC) -o build/$@ $^ $(LDFLAGS) $(LDLIBS)


# Linking example
main_example: core/main_example.o $(OBJECTS)
	$(CC) -o build/$@ $^ $(LDFLAGS) $(LDLIBS)

# Linking example2
main_example2: core/main_example2.o $(OBJECTS)
	$(CC) -o build/$@ $^ $(LDFLAGS) $(LDLIBS)

# Linking example3
main_example3: core/main_example3.o $(OBJECTS)
	$(CC) -o build/$@ $^ $(LDFLAGS) $(LDLIBS)

# Linking example5
main_example5: core/main_example5.o $(OBJECTS)
	$(CC) -o build/$@ $^ $(LDFLAGS) $(LDLIBS)

# Linking example4
main_example4: core/main_example4.o $(OBJECTS)
	$(CC) -o build/$@ $^ $(LDFLAGS) $(LDLIBS)

# Linking test
main_test: test/main.test.o $(OBJECTS_TEST)
	$(CC) -o build/$@ $^ $(LDFLAGS) $(LDLIBS)

# Coverage
coverage: all
	lcov --capture --directory . --output-file coverage.info
	genhtml coverage.info --output-directory coverage_html


# Compilation
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@




# Cleaning options

DFILES := $(shell find core test view control -name '*.d')
OFILES := $(shell find core test view control -name '*.o')
GCDAFILES := $(shell find core test view control -name '*.gcda')
GCNOFILES := $(shell find core test view control -name '*.gcno')

clean:
	$(RM) -f $(DFILES) $(OFILES) $(GCDAFILES) $(GCNOFILES)
	$(RM) -r -f $(DOCREP) $(BLDREP)
	$(RM) -f *.gc* *.info
	$(RM) -r -f coverage_html





include $(DFILES) 
