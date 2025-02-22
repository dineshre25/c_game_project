
############
# Makefile #
############

CC			= gcc
CFLAGS		= -Wall -Wextra -MMD
LDFLAGS		= #-L/usr/local/lib
LIB			= -lm -lcsfml-graphics -lcsfml-window -lcsfml-audio -lcsfml-system -lcmocka
DOCREP		= doc
BLDREP		= build

# Are declared as PHONY the following:
.PHONY: all clean


# Activates Debug
DEBUG=yes
ifeq ($(DEBUG),yes)
CFLAGS+=-g
endif


# Activates Testing
TEST=yes
ifeq ($(TEST),yes)
all: create_build_dir main_test run_test
endif


all: main


run_test:
	./main_test

create_build_dir:
	$(shell mkdir ./build)



# Linking
main: core/main.o view/display.o core/Point.o core/Animation.o
	$(MAKE) create_build_dir
	$(CC) $(CFLAGS) $(addprefix build/, $^) $(LDFLAGS) $(LDLIBS) -o build/$@



# Linking test
main_test: test/main.test.o core/Point.o core/Animation.o
	$(CC) $(CFLAGS) $(addprefix build/, $^) $(LDFLAGS) $(LDLIBS) -o build/$@
#	$(CC) $(LDFLAGS) $^ $(LIB) -o $@
#test/main.test.o test/Animation.test.o

# Compilation
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@ 



# Cleaning options
clean:
	$(RM) -f *.o *.d *.~ main -r ./$(DOCREP)
#	$(RM) -r $(DOCDOS)
	
include $(wildcard .d) 
