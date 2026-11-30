#ifndef SORTS_H
#define SORTS_H

#include "stack.h"

void insertion_sort(int *array, int len);
void merge_sort(int *array, int len);
void stack_insertion_sort(Stack *stack);
void stack_merge_sort(Stack *stack);

#endif