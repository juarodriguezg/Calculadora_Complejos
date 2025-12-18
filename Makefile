CC = gcc
CFLAGS = -Wall -g -lm
BISON = bison
FLEX = flex

TARGET = calc_complex
SOURCES = calc_complex.tab.c lex.yy.c
OBJECTS = $(SOURCES:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) -o $@ $^ $(CFLAGS)

calc_complex.tab.c calc_complex.tab.h: calc_complex.y
	$(BISON) -d $<

lex.yy.c: calc_complex.l calc_complex.tab.h
	$(FLEX) $<

%.o: %.c
	$(CC) -c $< $(CFLAGS)

clean:
	rm -f $(TARGET) $(OBJECTS) calc_complex.tab.c calc_complex.tab.h lex.yy.c
.PHONY: all clean test