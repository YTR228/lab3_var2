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
void init_stack(ListItem **item){
    *item = NULL;
}
/*проверка пустоты*/
int isEmpty(ListItem *item){
    return item ==NULL;
}
/*добавление в конец*/
void push(ListItem **item, int num){
    ListItem* new_item = init_item(*item, num);

    if (new_item != NULL){
        *item = new_item;
    }
}
/*вытаскиваем последний элемент*/
int pop(ListItem **item) {
    if (isEmpty(*item)) {
        printf("Ошибка: попытка извлечь элемент из пустого стека\n");
        return -1;
    }
    
    ListItem* temp = *item; 
    int data = temp->data;        
    *item = temp->next;     
    
    free(temp);                   
    return data;
}
/*освобождаем стек вытаскивая все элементы*/
void free_stack(ListItem **item){
    while((isEmpty(*item) !=0)){
        pop(item);
    }
}

/*вывод стека*/
int print_stack(ListItem **item){
    if (item == NULL) {
        printf("Стек не инициализирован\n");
        return -1;
    }
    ListItem *temp;
    init_stack(&temp);

    while (isEmpty(*item) != 0) {
        int value = pop(item);
        printf("%d ", value);
        push(&temp, value);
    }
    printf("\n");

    while (isEmpty(&temp) != 0) {
        push(item, pop(&temp));
    }

    free_stack(&temp);
    return 0;
}

/*копируюм стек в непустой стек*/
int copy_stack(ListItem **original, ListItem **copy) {
    if (original == NULL || copy == NULL) {
        return -1;
    }

    ListItem *temp;
    init_stack(&temp);

    while (isEmpty(*original) == 0) {
        int value = pop(original);
        push(&temp, value);
    }

    while (isEmpty(temp) == 0) {
        int value = pop(&temp);
        push(copy, value);
        push(original, value);
    }

    free_stack(&temp);
    return 0;
}