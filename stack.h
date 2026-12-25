#ifndef STACK_H
#define STACK_H

typedef struct Stack Stack;

Stack *init_stack();
int isEmpty(Stack *item);
int stack_size(Stack *item);
int push(Stack *item, int num);
int pop(Stack *item);
void free_stack(Stack *item);
int copy_stack(Stack *original, Stack *copy);

#endif

