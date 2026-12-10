#ifndef STACK_H
#define STACK_H
#include <stdio.h>
#include <stdlib.h>


typedef struct ListItem {
    int data;               
    struct ListItem* next;  
} ListItem;

typedef struct Stack {
    ListItem* top;  
} Stack;
ListItem* init_item(ListItem* next, int data);
int top(Stack *item);
int stack_size(Stack *item);
void init_stack(Stack *item);
int isEmpty(Stack *item);
void push(Stack *item, int num);
int pop(Stack *item);
void free_stack(Stack *item);
int print_stack(Stack *item);
int copy_stack(Stack *original, Stack *copy);
#endif

