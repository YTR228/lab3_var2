#ifndef STACK_H
#define STACK_H



typedef struct ListItem {
    int data;               
    struct ListItem* next;  
} ListItem;

typedef struct Stack {
    ListItem* top;  
} Stack;


void init_stack(Stack *item);
int isEmpty(Stack *item);
int stack_size(Stack *item);
int push(Stack *item, int num);
int pop(Stack *item);
void free_stack(Stack *item);
int copy_stack(Stack *original, Stack *copy);

#endif

