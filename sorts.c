#include <stdio.h>
#include <stdlib.h>
#include "stack.h"
#include "sorts.h"

void stack_insertion_sort(Stack *stack) {
    if (stack == NULL || isEmpty(stack)) {
        return;
    }
    Stack temp;
    init_Stack(&temp, 1);

    while (!isEmpty(stack)) {
        int value = pop(stack);
        while (!isEmpty(&temp) && top(&temp) > value) {
            push(stack, pop(&temp));
        }
        push(&temp, value);
    }
    while (!isEmpty(&temp)) {
        push(stack, pop(&temp));
    }
    free_Stack(&temp);
}




void stack_merge_sort(Stack *stack) {
    if (isEmpty(stack) || stack_size(stack) == 1) {
        return;
    }

    Stack left, right, merged;
    init_Stack(&left,1);
    init_Stack(&right,1);
    init_Stack(&merged,1);

    int turn = 0;
    while (!isEmpty(stack)) {
        if (turn % 2 == 0) {
            push(&left, pop(stack));
        } else {
            push(&right, pop(stack));
        }
        turn++;
    }

    stack_merge_sort(&left);
    stack_merge_sort(&right);

    while (!isEmpty(&left) && !isEmpty(&right)) {
        if (top(&left) < top(&right)) {
            push(&merged, pop(&left));
        } else {
            push(&merged, pop(&right));
        }
    }
    while (!isEmpty(&left)) {
        push(&merged, pop(&left));
    }
    while (!isEmpty(&right)) {
        push(&merged, pop(&right));
    }

    while (!isEmpty(&merged)) {
        push(stack, pop(&merged));
    }

    free_Stack(&left);
    free_Stack(&right);
    free_Stack(&merged);
}
