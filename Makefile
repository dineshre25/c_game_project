
#Makefile

CC = gcc
CFLAGS= -Wall -Wextra -MMD
LDFLAGS= -L/usr/local/lib
LIB= -lm -lcsfml-graphics -lcsfml-window -lcsfml-audio -lcsfml-system
SAFEFILE= 
SAFEDOS=
DOCDOS= doc .idea

DEBUG=no
ifeq ($(DEBUG),yes)
CFLAGS+=-g
endif

all: main

#Linking
main: main.o display.o Point.o
	$(CC) $(LDFLAGS) $^ $(LIB) -o $@


#Compilation
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@ 
	
clean:
	$(RM) -f *.o *.d *.~ main
	$(RM) -r $(DOCDOS)
	
clean_s:
	mkdir -p $(SAFEDOS)
	mv $(SAFEFILE) ./$(SAFEDOS)
	$(RM) -f *.o *.d *.~ main
	$(RM) -r $(DOCDOS)
	mv $(SAFEDOS)/* ./
	$(RM) -r $(SAFEDOS)

include $(wildcard .d) 
