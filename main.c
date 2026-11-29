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
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        file_reading(argv[2]);
        return 0;
    }
    if (argc == 3 && strcmp(argv[1], "--benchmark") == 0) {
        return run_benchmark(argv[2]);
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

        Stack q;
        init_Stack(&q, 1);
        int n = parse_line(input, &q);

        if (n == -1) {
            printf("Ошибка: вводите только целые числа.\n");
        } else if (n == 0) {
            printf("Ошибка: вы ничего не ввели.\n");
        } else {
            /* Перекладываем стек в массив по порядку */
            int *array = malloc(n * sizeof(int));
            if (array == NULL) {
                printf("Не хватило памяти.\n");
                free_Stack(&q);
                return 1;
            }
            for (int i = 0; i < n; i++) {
                array[i] = pop(&q);
            }
            for (int i = 0; i < n / 2; i++) {
                int temp = array[i];
                array[i] = array[n - 1 - i];
                array[n - 1 - i] = temp;
            }


            printf("Исходный ряд: ");
            for (int i = 0; i < n; i++) {
                printf("%d ", array[i]);
            }
            printf("\n");

            file_appending("output.txt", array, n, "Исходный ряд:");
            int *insertion_array = malloc(n * sizeof(int));
            if (insertion_array == NULL) {
                printf("Не хватило памяти.\n");
                free(array);
                free_Stack(&q);
                return 1;
            }
            memcpy(insertion_array, array, n * sizeof(int));

            int *merge_array = malloc(n * sizeof(int));
            if (merge_array == NULL) {
                printf("Не хватило памяти.\n");
                free(array);
                free(insertion_array);
                free_Stack(&q);
                return 1;
            }
            memcpy(merge_array, array, n * sizeof(int));

            double selection_time = time_spent(insertion_sort, insertion_array, n); 
            printf("Время сортировки вставками: %f секунд\n", selection_time);
            double quick_time = time_spent(merge_sort, merge_array, n);
            printf("Время сортировки слиянием: %f секунд\n", quick_time);
            printf("\n");
            printf("Отсортированный ряд: ");
            for (int i = 0; i < n; i++) {
                printf("%d ", merge_array[i]);
            }
            file_appending("output.txt", insertion_array, n, "Отсортированный ряд:");
            
            
            free(array);
            free(insertion_array);
            free(merge_array);
        }
        free_Stack(&q);
        printf("\n");
        printf("Повторить? (y/n): ");
        if (fgets(input, sizeof(input), stdin) == NULL || input[0] != 'y') {
            break;
        }
    }
    return 0;
}