#include <stdio.h>
#include <stdlib.h>
#include "stack.h"
#include "sorts.h"

void stack_insertion_sort(Stack *stack) {
    if (stack == NULL || (isEmpty(stack))) {
        return;
    }

    Stack *temp = init_stack();


    if (temp == NULL) {
        return;
    }

    while (!isEmpty(stack)) {
        int value = pop(stack);

        while (!isEmpty(temp)) {
            int current = pop(temp);

            if (current > value) {
                push(stack, current);
            } else {
                push(temp, current);
                break;
            }
        }

        push(temp, value);
    }

    while (!isEmpty(temp)) {
        push(stack, pop(temp));
    }

    free_stack(temp);
}



void stack_merge_sort(Stack *stack) {
    if (stack == NULL || isEmpty(stack) || stack_size(stack) == 1) {
        return;
    }

    

    Stack *left = init_stack() , *right = init_stack(), *merged = init_stack();
    if (left == NULL || right == NULL || merged == NULL) {
        free_stack(left);
        free_stack(right);
        free_stack(merged);
        return;
    }

    int turn = 0;
    while (!isEmpty(stack)) {
        if (turn % 2 == 0) {
            push(left, pop(stack));
        } else {
            push(right, pop(stack));
        }
        turn++;
    }

    stack_merge_sort(left);
    stack_merge_sort(right);

    while (!isEmpty(left) && !isEmpty(right)) {
        int a = pop(left);
        int b = pop(right);

        if (a < b) {
            push(merged, a);
            push(right, b);
        } else {
            push(merged, b);
            push(left, a);
        }
    }
    while (!isEmpty(left)) {
        push(merged, pop(left));
    }
    while (!isEmpty(right)) {
        push(merged, pop(right));
    }

    while (!isEmpty(merged)) {
        push(stack, pop(merged));
    }

    free_stack(left);
    free_stack(right);
    free_stack(merged);
}
