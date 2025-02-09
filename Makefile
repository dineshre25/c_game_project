
############
# Makefile #
############

CC= gcc
CFLAGS= -Wall -Wextra -MMD
LDFLAGS= #-L/usr/local/lib
LIB= -lm -lcsfml-graphics -lcsfml-window -lcsfml-audio -lcsfml-system
SAFEFILE= 
SAFEDOS=
DOCDOS= doc

# Are declared as PHONY the following:
.PHONY: all clean clean_s clean_doc
#refs/remotes/origin/dev


# Activates Debug
DEBUG=no
ifeq ($(DEBUG),yes)
CFLAGS+=-g
endif


# Activates Testing
TEST=no
ifeq ($(TEST),yes)
all: UTest_counter run_test
endif


all: main

# Linking
main: core/main.o view/display.o core/Point.o
	$(CC) $(LDFLAGS) $^ $(LIB) -o $@


# Compilation
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@ 



# Cleaning options
clean:
	$(RM) -f *.o *.d *.~ main -r $(DOCDOS)
#	$(RM) -r $(DOCDOS)
	
clean_s:
	mkdir -p $(SAFEDOS)
	mv $(SAFEFILE) ./$(SAFEDOS)
	$(RM) -f *.o *.d *.~ main
	$(RM) -r $(DOCDOS)
	mv $(SAFEDOS)/* ./
	$(RM) -r $(SAFEDOS)

include $(wildcard .d) 
