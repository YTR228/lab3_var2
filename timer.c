#include <time.h>
#include "stack.h"
#include "timer.h"

double time_spent(void (*func)(Stack *), Stack *stack) {
    clock_t start = clock();
    func(stack);
    clock_t end = clock();
    return (double)(end - start) / CLOCKS_PER_SEC;
}  