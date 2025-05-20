
############
# Makefile #
############

CC		:= gcc
CFLAGS		:= -Wall -Wextra -MMD 
LDFLAGS		:= #-L/usr/local/lib 
LDLIBS		:= -lm -lcsfml-graphics -lcsfml-window -lcsfml-audio -lcsfml-system -lcmocka
DOCREP		:= doc
BLDREP		:= build


# Are declared as PHONY the following:
.PHONY: all clean


all: create_build_dir main_example main


# Activates Debug
DEBUG:=yes
ifeq ($(DEBUG),yes)
CFLAGS+=-g -O0
endif


# Activates Testing
TEST:=no
ifeq ($(TEST),yes)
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


# Linking
main: core/main.o core/debug.o view/display.o view/renders.o core/Point.o core/Block.o core/Map.o core/Hitbox.o control/Level.o core/Character.o core/Point.o core/Animation.o core/AnimationGroup.o view/menu.o
	$(CC) $(CFLAGS) $^ $(LDFLAGS) $(LDLIBS) -o build/$@


# Linking example
main_example: core/main_example.o core/debug.o view/display.o view/renders.o core/Point.o core/Block.o core/Map.o core/Hitbox.o control/Level.o core/Character.o core/Point.o core/Animation.o core/AnimationGroup.o view/menu.o
	$(CC) $(CFLAGS) $^ $(LDFLAGS) $(LDLIBS) -o build/$@


# Linking test
main_test: test/main.test.o core/debug.o core/Point.o core/Animation.o core/AnimationGroup.o core/Hitbox.o core/Character.o core/Block.o core/Map.o control/Level.o view/display.o view/renders.o view/menu.o
	$(CC) $(CFLAGS) $^ $(LDFLAGS) $(LDLIBS) -o build/$@

# Compilation
%.o: %.c
	$(CC) $(CFLAGS) -c $^ -o $@ 




# Cleaning options
DFILES := $(shell find core test view control -name '*.d')
OFILES := $(shell find core test view control -name '*.o')

clean:
	$(RM) -f $(DFILES) $(OFILES)
	$(RM) -r -f $(DOCREP) $(BLDREP)





include $(DFILES) 
