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
            file_reading(argv[i + 1]);
            return 0;
        }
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

        Stack stack;
        init_Stack(&stack, 1);
        int n = parse_line(input, &stack);

        if (n == -1) {
            printf("Ошибка: вводите только целые числа.\n");
        } else if (n == 0) {
            printf("Ошибка: вы ничего не ввели.\n");
        } else {
            

            printf("Исходный ряд: ");
            print_stack(&stack);

            file_appending("output.txt", &stack, "Исходный ряд:");
            Stack insertion_stack;
            Stack merge_stack;
            init_Stack(&insertion_stack,1);
            init_Stack(&merge_stack,1);
            copy_stack(&stack, &insertion_stack);
            copy_stack(&stack, &merge_stack);
            double insertion_time = time_spent(stack_insertion_sort, &insertion_stack); 
            printf("Время сортировки вставками: %f секунд\n", insertion_time);
            double merge_time = time_spent(stack_merge_sort, &merge_stack); 
            printf("Время сортировки слиянием: %f секунд\n", merge_time);
            printf("\n");
            printf("Отсортированный ряд: ");
            print_stack(&insertion_stack);
            file_appending("output.txt", &insertion_stack, "Отсортированный ряд:");
            
            
            
            free_Stack(&insertion_stack);
            free_Stack(&merge_stack);
        }
        free_Stack(&stack);
        printf("\n");
        printf("Повторить? (y/n): ");
        if (fgets(input, sizeof(input), stdin) == NULL || input[0] != 'y') {
            break;
        }
    }
    return 0;
}