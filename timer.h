#ifndef TIMER_H
#define TIMER_H

#include <time.h>

double time_spent(void (*func)(int *, int), int *array, int n);

#endif