all: lab3

lab3: main.o sorts.o stack.o fileio.o timer.o benchmark.o
	gcc -o lab3 main.o sorts.o stack.o fileio.o timer.o benchmark.o
main.o: main.c sorts.h stack.h fileio.h timer.h benchmark.h
	gcc -Wall -Wextra -c -o main.o main.c
sorts.o: sorts.c sorts.h stack.h
	gcc -Wall -Wextra -c -o sorts.o sorts.c 
stack.o: stack.c stack.h
	gcc -Wall -Wextra -c -o stack.o stack.c
fileio.o: fileio.c fileio.h stack.h
	gcc -Wall -Wextra -c -o fileio.o fileio.c
timer.o: timer.c timer.h stack.h
	gcc -Wall -Wextra -c -o timer.o timer.c
benchmark.o: benchmark.c benchmark.h sorts.h stack.h fileio.h timer.h
	gcc -Wall -Wextra -c -o benchmark.o benchmark.c
.PHONY: clean
clean:
	rm -f *.o lab3