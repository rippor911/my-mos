.PHONY: clean
all: fibo

fibo: make_code
	gcc code/fibo.o code/main.o -o fibo

make_code: 
	$(MAKE) -C code

clean:
	$(MAKE) -C code clean
