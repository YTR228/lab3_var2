// #include <stdio.h>
// #include <stdlib.h>
// #include "deque.h"

// void init_deque(Deque *d, int capacity) {
//     d ->capacity = capacity;
//     if (capacity <= 0) {
//         printf("Вместимость не может быть меньше или равна 0\n");
//         exit(1);
//     }
//     d ->data = malloc(capacity * sizeof(int));
//     if (d -> data == NULL){
//         printf("Ошибка выделения памяти\n");
//         exit(1);
//     }    
//     d -> front = 0;
//     d -> size = 0;
//     d -> rear = 0;
// }

// void deque_pushback(Deque *d, int num){
//         if (d->size == d->capacity){
//         int *new_data = malloc(d->capacity *2 * sizeof(int));
//         if (new_data == NULL){
//             printf("Ошибка выделения памяти\n");
//             exit(1);
//         }
//         for (int i = 0; i< d->size; i++){
//             new_data[i] = (d->data)[(d->front + i) % d->capacity];
//         }
//         free(d->data);
//         d->data = new_data;
//         d->front = 0;
//         d->rear = d->size;
//         d->capacity *=2;
//         }
//     d-> data[d->rear] = num;
//     d->rear = (d->rear +1)%d->capacity;
//     d->size +=1;
// }

// void deque_pushfront(Deque *d, int num){
//     if (d->size == d->capacity){
//         int *new_data = malloc(d->capacity *2 * sizeof(int));
//         if (new_data == NULL){
//             printf("Ошибка выделения памяти\n");
//             exit(1);
//         }
//         for (int i = 0; i< d->size; i++){
//             new_data[i] = (d->data)[(d->front + i) % d->capacity];
//         }
//         free(d->data);
//         d->data = new_data;
//         d->front = 0;
//         d->rear = d->size;
//         d->capacity *=2;
//     }
//     d->front = (d->front - 1 + d->capacity) % d->capacity;
//     d->data[d->front] = num;
//     d->size += 1;
// }

// int deque_popback(Deque *d){
//     if (d->size == 0){
//         printf("Дек пуст\n");
//         exit(1);
//     }
//     d->rear = (d->rear - 1 + d->capacity) % d->capacity;
//     int value = d->data[d->rear];
//     d->size -= 1;
//     return value;
// }

// int deque_popfront(Deque *d){
//     if (d->size == 0){
//         printf("Дек пуст\n");
//         exit(1);
//     }
//     int value = d->data[d->front];
//     d->front = (d->front + 1) % d->capacity;
//     d->size -= 1;
//     return value;
// }

// void free_deque(Deque *d){
//     free(d->data);
//     d->data = NULL;
//     d->capacity = 0;
//     d->size = 0;
//     d->front = 0;
//     d->rear = 0;
// }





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