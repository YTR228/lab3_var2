#ifndef STACK_H
#define STACK_H
typedef struct {
    int *data;
    int top;
    int capacity;
} Stack;

void init_Stack(Stack *s, int capacity);
void push(Stack *s, int num);
int pop(Stack *s);
void free_Stack(Stack *s);
int stack_size(Stack *s);
Stack reverse_stack(Stack *s);
int print_stack(Stack *s);
int isEmpty(const Stack *s);
int top(Stack *s);
int copy_stack(Stack *original, Stack *copy);
#endif
