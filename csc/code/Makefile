.PHONY: clean

all: fibo.o main.o

fibo.o: fibo.c ../include/fibo.h
	bash modify.sh fibo.c char int
	gcc -I../include -Wall -c fibo.c -o fibo.o
main.o: main.c
	gcc -I../include -Wall -c main.c -o main.o

clean:
	rm *.o
