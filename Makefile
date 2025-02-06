
#Makefile

CC = gcc
CFLAGS= -Wall -Wextra -MMD
LDFLAGS= -L/usr/local/lib
LIB= -lm -lcsfml-graphics -lcsfml-window -lcsfml-audio -lcsfml-system
SAFEFILE= 
SAFEDOS=
DOCDOS= ./doc/

DEBUG=no
ifeq ($(DEBUG),yes)
CFLAGS+=-g
endif

all: main

#Compilation
main: main.o display.o
	$(CC) $(LDFLAGS) $^ $(LIB) -o $@


#Linking
%.O: %.c
	$(CC) $(CFLAGS) -c $< -o $@ 
	
clean:
	$(RM) -f *.o *.d *.~ main
	$(RM) -r .idea
	$(RM) -r doc
	
clean_s:
	mkdir -p $(SAFEDOS)
	mv $(SAFEFILE) ./$(SAFEDOS)
	$(RM) -f *.o *.d *.~ main
	$(RM) -r .idea
	$(RM) -r doc
	mv $(SAFEDOS)/* ./
	$(RM) -r $(SAFEDOS)
clean_doc:
	$(RM) -r $(DOCDOS)

include $(wildcard .d) 
