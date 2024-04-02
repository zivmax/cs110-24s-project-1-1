CC = gcc
CFLAGS = -g -std=c11 -Wpedantic -Wall -Wextra -Werror -Wvla
MEMCHECK=valgrind --tool=memcheck --leak-check=full --track-origins=yes
SHELL := /bin/bash

all: 
	$(CC) $(CFLAGS) -o main main.c src/assembler.c src/util.c

memcheck: all
	$(MEMCHECK) ./main ./test/test.S ./test/test.out

all_test: all
	./main ./test/all_test/input.S ./test/all_test/output.txt
	diff <(nl ./test/all_test/output.txt) <(nl ./test/all_test/ref.txt) -y

error_test: all
	./main ./test/error_test/input.S ./test/error_test/output.txt
	diff <(nl ./test/error_test/output.txt) <(nl ./test/error_test/ref.txt) -y

spec_test: all
	./main ./test/spec_test/input.S ./test/spec_test/output.txt
	diff <(nl ./test/spec_test/output.txt) <(nl ./test/spec_test/ref.txt) -y

overflow_test: all
	./main ./test/overflow_test/input.S ./test/overflow_test/output.txt
	diff <(nl ./test/overflow_test/output.txt) <(nl ./test/overflow_test/ref.txt) -y

pseudo_test: all
	./main ./test/pseudo_test/input.S ./test/pseudo_test/output.txt
	diff <(nl ./test/pseudo_test/output.txt) <(nl ./test/pseudo_test/ref.txt) -y

R_test: all
	./main ./test/R_test/input.S ./test/R_test/output.txt
	diff <(nl ./test/R_test/output.txt) <(nl ./test/R_test/ref.txt) -y

I_test: all
	./main ./test/I_test/input.S ./test/I_test/output.txt
	diff <(nl ./test/I_test/output.txt) <(nl ./test/I_test/ref.txt) -y

S_test: all
	./main ./test/S_test/input.S ./test/S_test/output.txt
	diff <(nl ./test/S_test/output.txt) <(nl ./test/S_test/ref.txt) -y

SB_test: all
	./main ./test/SB_test/input.S ./test/SB_test/output.txt
	diff <(nl ./test/SB_test/output.txt) <(nl ./test/SB_test/ref.txt) -y
	
U_test: all
	./main ./test/U_test/input.S ./test/U_test/output.txt
	diff <(nl ./test/U_test/output.txt) <(nl ./test/U_test/ref.txt) -y

UJ_test: all
	./main ./test/UJ_test/input.S ./test/UJ_test/output.txt
	diff <(nl ./test/UJ_test/output.txt) <(nl ./test/UJ_test/ref.txt) -y

clean:
	rm -f ./main
