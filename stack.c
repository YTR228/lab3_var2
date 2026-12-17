#include <stdio.h>
#include <stdlib.h>
#include "stack.h"



ListItem* init_item(ListItem* next, int data){
    ListItem* item = (ListItem* )malloc(sizeof(ListItem));
    if (item == NULL){
        printf("Ошибка выделения памяти \n");
        return NULL;
    }
    item->next = next;
    item->data  = data;
    return item;
}



/*инициалиазция стека*/
// void init_stack(Stack *item){
//     item->top = NULL;
// }



/*проверка пустоты*/
int isEmpty(Stack *item){
    return item->top ==NULL;
}



/*добавление в конец*/
void push(Stack *item, int num){
    ListItem* new_item = init_item(item->top, num);

    if (new_item != NULL){
        item->top = new_item;
    }
}
/*вытаскиваем последний элемент*/
int pop(Stack *item) {
    if (isEmpty(item)) {
        printf("Ошибка: попытка извлечь элемент из пустого стека\n");
        return -1;
    }
    
    ListItem* temp = item->top; 
    int data = temp->data;        
    item->top = temp->next;     
    
    free(temp);                   
    return data;
}



/*возвращаем последний элемент без удаления*/
// int top(Stack *item) {
//     if (isEmpty(item)) {
//         printf("Ошибка: попытка получить элемент из пустого стека\n");
//         return -1;
//     }
//     return item->top->data;
// }



/*возвращаем размер стека*/
int stack_size(Stack *item) {
    if (item == NULL) {
        printf("Стек не инициализирован\n");
        return -1;
    }

    int size = 0;
    ListItem* current = item->top;
    while (current != NULL) {
        size++;
        current = current->next;
    }
    return size;
}



/*освобождаем стек вытаскивая все элементы*/
void free_stack(Stack *item){
    while(!isEmpty(item)){
        pop(item);
    }
}

/*вывод стека*/
int print_stack(Stack *item) {
    if (item == NULL) {
        return -1;
    }

    Stack temp= {NULL};

    while (!isEmpty(item)) {
        int value = pop(item);

        printf("%d ", value);

        push(&temp, value);
    }

    while (!isEmpty(&temp)) {
        push(item, pop(&temp));
    }

    printf("\n");

    free_stack(&temp);
    return 0;
}



/*копируюм стек в непустой стек*/
int copy_stack(Stack *source, Stack *destination) {
    if (source == NULL || destination == NULL) {
        printf("Ошибка: один из стеков не инициализирован\n");
        return -1;
    }

    ListItem* current = source->top;
    Stack temp_stack = {NULL};

    while (current != NULL) {
        push(&temp_stack, current->data);
        current = current->next;
    }

    while (!isEmpty(&temp_stack)) {
        push(destination, pop(&temp_stack));
    }

    return 0;
}



// /*возвращаем элемент по номеру*/
// int get_stack_item_by_index(Stack *s, int index) {
//     Stack tmp;
//     init_stack(&tmp);
//     int size = stack_size(s);
//     int result = -1;

//     if (index < 0 || index >= size)
//         return -1;

//     for (int i = 0; i < size; i++) {
//         push(&tmp, pop(s));
//     }

//     for (int i = 0; i < size; i++) {
//         int num = pop(&tmp);

//         if (i == index) {
//             result = num;
//         }

//         push(s, num);
//     }
//     free_stack(&tmp);

//     return result;
// }

// int del_stack_item_by_index(Stack *s, int index) {
//     Stack tmp;
//     int size = stack_size(s);
//     int result = -1;
//     init_stack(&tmp);

//     if (index < 0 || index >= size)
//         return -1;

//     for (int i = 0; i < size; i++) {
//         push(&tmp, pop(s));
//     }

//     for (int i = 0; i < size; i++) {
//         int num = pop(&tmp);

//         if (i == index) {
//             result = num;
//         } else {
//             push(s, num);
//         }
//     }
//     free_stack(&tmp);

//     return result;
// }