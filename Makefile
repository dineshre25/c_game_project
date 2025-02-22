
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


all: create_build_dir main


# Activates Debug
DEBUG=yes
ifeq ($(DEBUG),yes)
CFLAGS+=-g
endif


# Activates Testing
TEST=yes
ifeq ($(TEST),yes)
all: main_test run_test
endif



run_test:
	./main_test

create_build_dir:
	$(shell mkdir ./build)



main: view/display.o core/Point.o core/Animation.o
	$(CC) $(CFLAGS) $(addprefix build/, $^) $(LDFLAGS) $(LDLIBS) -o build/$@

# Linking
#main: main.o display.o Point.o Animation.o
#	$(MAKE) create_build_dir
#	$(CC) $(CFLAGS) $(addprefix build/, $^) $(LDFLAGS) $(LDLIBS) -o build/$@



# Linking test
#main_test: main.test.o Point.o Animation.o
#	$(CC) $(CFLAGS) $(addprefix build/, $^) $(LDFLAGS) $(LDLIBS) -o build/$@
#	$(CC) $(LDFLAGS) $^ $(LIB) -o $@
#test/main.test.o test/Animation.test.o

# Compilation
%.o: %.c
	$(CC) $(CFLAGS) -c $^ -o $@ 

# Compilation
#%.test.o: %.test.c
#	$(CC) $(CFLAGS) -c $^ -o ./build/$@ 

# Compilation
#test/%.test.o: test/%.test.c
#	$(CC) $(CFLAGS) -c $^ -o build/$@ 

# Compilation
#core/%.o: core/%.c
#	$(CC) $(CFLAGS) -c $^ -o build/$@ 

# Compilation
#view/%.o: view/%.c
#	$(CC) $(CFLAGS) -c $^ -o build/$@ 




# Cleaning options
DFILES := $(shell find core test view -name '*.d')
OFILES := $(shell find core test view -name '*.o')
clean:
	$(RM) -f **.o **.d *.~ main main_test $(DFILES) $(OFILES) -r ./$(DOCREP) ./$(BLDREP)
#	$(RM) -r $(DOCDOS)
	
include $(wildcard .d) 
