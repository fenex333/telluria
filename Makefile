CC = gcc -ansi -pedantic -fmax-errors=1
CFLAGS = -s -O3 -Wno-overlength-strings

TARGETS = src/compiler.o src/hashmap.o src/macros.o src/main.o \
		src/tokenizer.o src/util.o src/debug.o src/string.o

tll: $(TARGETS)
	$(CC) -static src/*.o -o tll

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f tll src/*.o
