#include <stdio.h>
#include <stdlib.h>
#include "stack.h"
#include "sorts.h"
/*сортировка вставками для массива*/
void insertion_sort(int *array, int len){
    for (int i = 1; i < len; i++){
        int j = i - 1;
        while(j >= 0 && array[j] > array[j + 1]){
            int temp = array[j];
            array[j] = array[j + 1];
            array[j + 1] = temp;
            j--;
        }
    }

}

void merge(int *array, int left, int mid, int right) {
    int it1 = 0;
    int it2 =0;
    int *result = malloc((right - left) * sizeof(int));
    if (result == NULL) {
        printf("Не хватило памяти.\n");
        return;
    }

    while (left + it1 < mid && mid + it2 < right) {
        if (array[left + it1] < array[mid + it2]) {
            result[it1 + it2] = array[left + it1];
            it1++;
        } else {
            result[it1 + it2] = array[mid + it2];
            it2++;
        }
    }
    while (left + it1 < mid) {
        result[it1 + it2] = array[left + it1];
        it1++;
    }
    while (mid + it2 < right) {
        result[it1 + it2] = array[mid + it2];
        it2++;
    }
    for (int i = 0; i < it1 + it2; i++) {
        array[left + i] = result[i];
    }
    free(result);
}
/*мердж сорт для массива*/
void merge_sort(int *array, int len) {
    for (int i = 1; i < len; i *= 2) {
        for (int j = 0; j < len - i; j += 2 * i) {
            merge(array, j, j + i, (j + 2 * i < len) ? j + 2 * i : len);
        }
    }
}



void stack_insertion_sort(Stack *stack) {
    if (stack == NULL || isEmpty(stack)) {
        return;
    }
    Stack temp;
    init_Stack(&temp, stack->capacity > 0 ? stack->capacity : 1);

    while (!isEmpty(stack)) {
        int value = pop(stack);
        while (!isEmpty(&temp) && temp.data[temp.top] > value) {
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
