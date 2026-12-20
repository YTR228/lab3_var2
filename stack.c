#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

void init_stack(Stack *item) {
    item->top = NULL;
}

int isEmpty(Stack *item) {
    return (item->top == NULL);
}


/*добавление в конец*/
int push(Stack *item, int num){
    ListItem *new_item = malloc(sizeof(ListItem));
    if (new_item == NULL){
        return 1;
    }
    new_item -> data = num;
    new_item -> next  = item -> top;
    item -> top = new_item;
    return 0;
}

/*вытаскиваем последний элемент*/
int pop(Stack *item) {
    if ((isEmpty(item))) {
        return -1;
    }
    
    ListItem* temp = item -> top; 
    int data = temp -> data;           
    
    item -> top = temp -> next;
    free(temp);                   

    return data;
}



/*возвращаем размер стека*/
int stack_size(Stack *item) {
    if (item == NULL) {
        return -1;
    }

    int size = 0;
    ListItem* current = item -> top;
    while (current != NULL) {
        size++;
        current = current -> next;
    }
    return size;
}



/*освобождаем стек вытаскивая все элементы*/
void free_stack(Stack *item){
    while(!isEmpty(item)){
        pop(item);
    }
}



/*копируюм стек в непустой стек*/
int copy_stack(Stack *source, Stack *destination) {
    if (source == NULL || destination == NULL || source == destination) {
        return -1;
    }
    Stack temp_stack;
    init_stack(&temp_stack);
    while (!isEmpty(source)) {
        push(&temp_stack, pop(source));
    }
    while (!isEmpty(&temp_stack)) {
        int value = pop(&temp_stack);
        push(source, value);
        push(destination, value);
    }
    return 0;
}
