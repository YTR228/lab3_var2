.PHONY: all clean

all: lab3

Cflags = -O3 -Wall -Wextra
lab3: main.o sorts.o stack.o fileio.o timer.o benchmark.o
	gcc $(Cflags) -o lab3 main.o sorts.o stack.o fileio.o timer.o benchmark.o

main.o: main.c sorts.h stack.h fileio.h timer.h benchmark.h
	gcc $(Cflags) -c -o main.o main.c

sorts.o: sorts.c sorts.h stack.h
	gcc $(Cflags) -c -o sorts.o sorts.c 

stack.o: stack.c stack.h
	gcc $(Cflags) -c -o stack.o stack.c

fileio.o: fileio.c fileio.h stack.h
	gcc $(Cflags) -c -o fileio.o fileio.c

timer.o: timer.c timer.h stack.h
	gcc $(Cflags) -c -o timer.o timer.c

benchmark.o: benchmark.c benchmark.h sorts.h stack.h fileio.h timer.h
	gcc $(Cflags) -c -o benchmark.o benchmark.c

clean:
	rm -f *.o lab3