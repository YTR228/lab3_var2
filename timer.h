#ifndef TIMER_H
#define TIMER_H

#include <time.h>
#include "stack.h"

double time_spent(void (*func)(Stack *), Stack *stack);

#endif