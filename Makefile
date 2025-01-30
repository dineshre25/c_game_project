
#Makefile

CC=gcc
CFLAGS= -Wall -Wextra -MMD
LDFLAGS= -L/local/lib
LIB= 


all: main

main: main.o
	$(CC) $(CFLAGS) -o $@ $^

%.o:%.c
	$(CC) $(CFLAGS) $^ -o $@


clean:
	rm main
	rm *.o
	rm *.d
	rm *.~
