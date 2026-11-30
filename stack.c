#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

void init_Stack(Stack *s, int capacity){
    if (capacity <= 0) {
        printf("Вместимость не может быть меньше или равна 0\n");
        exit(1);
    }
    s->capacity = capacity;
    s->data = malloc(capacity * sizeof(int));
    if (s->data == NULL){
        printf("Ошибка выделения памяти\n");
        exit(1);
    }    
    s->top = -1;
}

void push(Stack *s, int num){
    if (s->top + 1 == s->capacity){
        int *new_data = malloc(s->capacity *2 * sizeof(int));
        if (new_data == NULL){
            printf("Ошибка выделения памяти\n");
            exit(1);
        }
        for (int i = 0; i <= s->top; i++){
            new_data[i] = s->data[i];
        }
        free(s->data);
        s->data = new_data;
        s->capacity *=2;
    }
    s->top += 1;
    s->data[s->top] = num;
}

int pop(Stack *s){
    if (s->top == -1){
        printf("Стек пуст\n");
        exit(1);
    }
    int value = s->data[s->top];
    s->top -= 1;
    return value;
}

void free_Stack(Stack *s){
    free(s->data);
    s->data = NULL;
    s->capacity = 0;
    s->top = -1;
}
int stack_size(Stack *s){
    return s->top + 1;
}

int print_stack(Stack *s){
    if (s == NULL){
        printf('Стек не инициализирован\n');
        return -1;
    }
    for (int i = s->top; i >= 0; i--) {
        printf("%d ", s->data[i]);
    }
    printf("\n");
    return 0;
}