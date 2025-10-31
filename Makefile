CFLAGS = -Wall -g
objects = main.o lexer.o parse.o tree.o

parse: $(objects)
	gcc -o parse $(objects) $(CFLAGS)

main.o: main.c
lexer.o: lexer.c lexer.h
parse.o: parse.c parse.h
tree.o: tree.c tree.h

.PHONY: clean

clean:
	rm $(objects)
