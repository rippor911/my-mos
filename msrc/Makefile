include makefile.inc

COMMON_FILE = main.c post_calc.c common.h

run: casegen ver1 ver2
# TODO: fill the remaining commands
	./casegen $(CASE_NUM) $(INPUT_FILE)
	./ver1 $(INPUT_FILE)
	./ver2 $(INPUT_FILE)

# TIPS: casegen, instead of casegen.c , is one of the dependencies, why?
all: casegen ver1 ver2 # TODO: fill the remaining dependency

ver1: $(COMMON_FILE) calc1.c  # TODO: fill the remaining dependency
# TODO: fill the remaining commands
	gcc -I. post_calc.c main.c calc1.c -o ver1
ver2: $(COMMON_FILE) calc2.c # TODO: fill the remaining dependency
# TODO: fill the remaining commands
	gcc -I. post_calc.c main.c calc2.c -o ver2

casegen: casegen.c 
	gcc casegen.c -o casegen

clean:
# TODO: fill the clean command
	rm -f casegen ver1 ver2 *.txt
# TODO: setup PHONY rules
.PHONY: clean run
