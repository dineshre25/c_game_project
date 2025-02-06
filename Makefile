
#Makefile

CC = gcc
CFLAGS= -Wall -Wextra -MMD
LDFLAGS= -L/usr/local/lib
LIB= -lm -lcsfml-graphics -lcsfml-window -lcsfml-audio
SAFEFILE= 
SAFEDOS=
DOCDOS= ./doc/

DEBUG=no
ifeq ($(DEBUG),yes)
CFLAGS+=-g
endif

all: main

#Compilation
main: main.o
	$(CC) $(LDFLAGS) $^ $(LIB) -o $@


#Linking
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@ 
	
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

include $(wildcard .d) 
