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
/*возращает перевернутый стэк*/
Stack reverse_stack(Stack *s){
    Stack temp;
    int size = stack_size(s);
    init_Stack(&temp,size > 0 ? size : 1);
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
    Stack temp;
    int size = stack_size(s);
    init_Stack(&temp, size >0 ? size : 1);

    for (int i =0; i < size; i++){
        int value = pop(s);
        printf("%d ", value);
        push(&temp, value);
    }
    for (int i = 0; i <size; i++){
        push(s, pop(&temp));
    }
    printf("\n");
    free_Stack(&temp);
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

/*копируем стек 1 в стек 2(стек 2 должен быть инициализирован!!!) без изменения первого*/
int copy_stack(Stack *original, Stack *copy){
    Stack temp;
    int a = 0;
    int size = stack_size(original);
    init_Stack(&temp, size>0 ? size : 1);
    for (int i = 0; i < size; i++){
        push(&temp, pop(original));
    }
    for (int i = 0; i<size; i++){
        a = pop(&temp);
        push(copy, a);
        push(original, a);
    }
    free_Stack(&temp);
    return 0;
}