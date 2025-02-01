
#Makefile

CC=gcc
CFLAGS= -Wall -Wextra -MMD
LDFLAGS= -L/local/lib
LIB= 


all: main

#Linking
main: main.o
	$(CC) -o $@ $^ $(LDFLAGS)

#Compiling
%.o:%.c
	$(CC) -o $@ -c $^ $(CFLAGS) 


clean_ex:
	rm main

clean:
	rm *.o
	rm *.d
	rm *.~
