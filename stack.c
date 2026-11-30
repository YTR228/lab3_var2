#include <stdio.h>
#include <stdlib.h>
#include "stack.h"
/*инитим стэк*/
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
/*добавляется в конец*/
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
/*последний зашел первый вышел*/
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
/*возращает перевернутый стэк не меняя оригинальный*/
Stack reverse_stack(Stack *s){
    Stack temp;
    int size = stack_size(s);
    init_Stack(&temp,size);
    for (int i = 0; i < size; i++){
        push(&temp, pop(s));
    }
    return temp;
}

int print_stack(Stack *s) {
    if (s == NULL || s->data == NULL) {
        printf("Стек не инициализирован\n");
        return -1;
    }
    for (int i = 0; i <= s->top; i++) {
        printf("%d ", s->data[i]);
    }
    printf("\n");
    return 0;
}


int isEmpty(const Stack *s) {
    return s == NULL || s->top == -1;
}
int top(Stack *s){
    if (s->top == -1){
        printf("Стек пуст\n");
        exit(1);
    }
    return s->data[s->top];
}