#include <time.h>
#include "timer.h"

double time_spent(void (*func)(int *, int), int *array, int n) {
    clock_t start = clock();
    func(array, n);
    clock_t end = clock();
    return (double)(end - start) / CLOCKS_PER_SEC;
}