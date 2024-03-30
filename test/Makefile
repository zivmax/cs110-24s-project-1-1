CC = gcc
CFLAGS = -O0 -g -ggdb3 -std=c11 -Wpedantic -Wall -Wextra -Werror -Wvla

all: tokenize_test parse_test

tokenize_test: clean
	$(CC) tokenize_test.c $(CFLAGS) -o tokenize_test

parse_test: clean 
	$(CC) parse_test.c $(CFLAGS) -o parse_test

clean:
	rm -f parse_test
	rm -f tokenize_test
	rm -f *.o
