
# Makefile

CC= gcc
CFLAGS= -Wall -Wextra -MMD
LDFLAGS= -L/usr/local/lib
LIB= -lm -lcsfml-graphics -lcsfml-window -lcsfml-audio
SAFEFILE= 
SAFEDOS=
DOCDOS= doc
# Are declared as PHONY
.PHONY: all clean clean_s clean_doc


# Activates Debug
DEBUG=no
ifeq ($(DEBUG),yes)
CFLAGS+=-g
endif


# Activates Testing
TEST=yes
ifeq ($(TEST),yes)
all: UTest_counter run_test
endif


all: main

#Compilation
main: main.o
	$(CC) $(LDFLAGS) $^ $(LIB) -o $@


#Linking
%.O: %.c
	$(CC) $(CFLAGS) -c $< -o $@ 



# Cleaning options
clean:
	$(RM) -f *.o *.d *.~ main
	
clean_s:
	mkdir -p $(SAFEDOS)
	mv $(SAFEFILE) ./$(SAFEDOS)
	$(RM) -f *.o *.d *.~ main
	mv $(SAFEDOS)/* ./
	$(RM) -r $(SAFEDOS)
clean_doc:
	$(RM) -r $(DOCDOS)


clean_doc:
	$(RM) -r $(DOCDOS)

include $(wildcard .d) 
