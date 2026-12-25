#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "stack.h"
#include "sorts.h"
#include "fileio.h"
#include "timer.h"
#include "benchmark.h"


int main(int argc, char *argv[]) {
    /* Режим файла: ./lab3 --file имя */
    for (int i = 1; i < argc - 1; i++) {
        if (strcmp(argv[i], "--file") == 0) {
            char *first = NULL;
            char *second = NULL;

            if (file_reading(argv[i + 1], &first, &second) != 0) {
                printf("Ошибка чтения файла\n");
                return 1;
            }
            if (first != NULL) {
                printf("%s\n", first);
            }
            if (second != NULL) {
                printf("%s\n", second);
            }
            free(first);
            free(second);
            return 0;
        }
    }
    if (argc == 3 && strcmp(argv[1], "--benchmark") == 0) {
        int n;
        double ts, tq;
        if (run_benchmark(argv[2], &n, &ts, &tq) != 0) {
            printf("Ошибка выполнения бенчмарка\n");
            return 1;
        }

        printf("Количество чисел: %d\n", n);
        printf("Сортировка вставками: %f секунд\n", ts);
        printf("Сортировка слиянием: %f секунд\n", tq);

        return 0;
    }

    /* Любые другие аргументы — ошибка */
    if (argc != 1) {
        printf("Использование: %s [--file имя_файла]\n", argv[0]);
        return 1;
    }
    
    char input[4096];

    while (1) {
        printf("Введите числа через пробел:\n");

        if (fgets(input, sizeof(input), stdin) == NULL) {   /* Ctrl+D */
            break;
        }

        Stack *stack = init_stack();
        if (stack == NULL) {
            printf("Ошибка выделения памяти\n");
            return 1;
        }
        int n = parse_line(input, stack);

        if (n == -1) {
            printf("Ошибка: вводите только целые числа.\n");
        } else if (n == 0) {
            printf("Ошибка: вы ничего не ввели.\n");
        } else {
            

            printf("Исходный ряд: ");
            
            Stack *temp_stack = init_stack();

            if (temp_stack == NULL) {
                free_stack(stack);
                printf("Ошибка выделения памяти\n");
                return 1;
            }
            while (!isEmpty(stack)) {
                int value = pop(stack);
                printf("%d ", value);
                push(temp_stack, value);
            }
            while (!isEmpty(temp_stack)) {
                push(stack, pop(temp_stack));
            }
            free_stack(temp_stack);
            printf("\n");

            file_appending("output.txt", stack, "Исходный ряд: ");

            Stack *insertion_stack = init_stack();
            Stack *merge_stack = init_stack();

            if (insertion_stack == NULL || merge_stack == NULL) {
                free_stack(insertion_stack);
                free_stack(merge_stack);
                free_stack(stack);
                printf("Ошибка выделения памяти\n");
                return 1;
            }
            
            copy_stack(stack, insertion_stack);
            copy_stack(stack, merge_stack);
            
            double insertion_time = time_spent(stack_insertion_sort, insertion_stack); 
            printf("Время сортировки вставками: %f секунд\n", insertion_time);
            double merge_time = time_spent(stack_merge_sort, merge_stack); 
            printf("Время сортировки слиянием: %f секунд\n", merge_time);
            
            printf("\n");
            
            printf("Отсортированный ряд: ");
            Stack *temp_stack2 = init_stack();
            if (temp_stack2 == NULL) {
                free_stack(insertion_stack);
                free_stack(merge_stack);
                free_stack(stack);
                printf("Ошибка выделения памяти\n");
                return 1;
            }
            while (!isEmpty(insertion_stack)) {
                int value = pop(insertion_stack);
                printf("%d ", value);
                push(temp_stack2, value);
            }
            while (!isEmpty(temp_stack2)) {
                push(insertion_stack, pop(temp_stack2));
            }
            free_stack(temp_stack2);
            
            printf("\n");
            
            file_appending("output.txt", insertion_stack, "Отсортированный ряд: ");
            
            
            
            free_stack(insertion_stack);
            free_stack(merge_stack);
        }
        free_stack(stack);
        printf("\n");
        int repeat = 0;
        while (1) {
            printf("Хотите продолжить y/n: ");
            if (fgets(input, sizeof(input), stdin) == NULL) {
                break;
            }
            if (strcmp(input, "y\n") == 0) {
                repeat = 1;
                break;
            } else if (strcmp(input, "n\n") == 0) {
                repeat = 0;
                break;
            } else {
                printf("Ошибка: введите 'y' или 'n'.\n");
            }

        }
        if (!repeat) {
            break;
        }
    }
    return 0;
}