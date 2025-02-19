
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
DEBUG=no
ifeq ($(DEBUG),yes)
CFLAGS+=-g
endif


# Activates Testing
TEST=no
ifeq ($(TEST),yes)
all: main_test run_test
endif


all: main

# Linking
main: core/main.o view/display.o core/Point.o core/Animation.o
	$(CC) $(LDFLAGS) $^ $(LIB) -o $@



# Linking test
main_test: test/main.test.o core/Point.o core/Animation.o
	$(CC) $(LDFLAGS) $^ $(LIB) -o $@
#test/main.test.o test/Animation.test.o

run_test:
	./main_test


# Compilation
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@ 



# Cleaning options
clean:
	$(RM) -f *.o *.d *.~ main main_test -r ./$(DOCREP)
#	$(RM) -r $(DOCDOS)
	
include $(wildcard .d) 
