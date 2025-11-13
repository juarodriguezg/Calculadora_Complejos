CC = gcc
CFLAGS = -Wall -g #-DYYDEBUG=1
LDFLAGS = -lm

all: calc_complex

calc_complex: calc_complex.tab.o lex.yy.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

calc_complex.tab.c calc_complex.tab.h: calc_complex.y
	bison -d calc_complex.y

lex.yy.c: calc_complex.l calc_complex.tab.h
	flex calc_complex.l

calc_complex.tab.o: calc_complex.tab.c
	$(CC) $(CFLAGS) -c $<

lex.yy.o: lex.yy.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f calc_complex *.o calc_complex.tab.c calc_complex.tab.h lex.yy.c

.PHONY: all clean