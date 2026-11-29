#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sorts.h"
#include "stack.h"
#include "fileio.h"
#include "timer.h"
#include "benchmark.h"

int run_benchmark(const char *in_name) {
    FILE *in = fopen(in_name, "r");
    if (in == NULL) {
        perror("Ошибка открытия файла");
        return 1;
    }

    char *line = read_line(in);   /* читаем одну строку любой длины */
    fclose(in);
    if (line == NULL) {
        printf("Файл пустой.\n");
        return 1;
    }

    Stack q;
    init_Stack(&q, 1);
    int n = parse_line(line, &q);
    free(line);

    if (n <= 0){
        printf("Ошибка: не удалось прочитать числа из файла.\n");
        free_Stack(&q);
        return 1;
    }
    int *a = malloc(n * sizeof(int));   /* копия для вставками */
    int *b = malloc(n * sizeof(int));   /* копия для слиянием */
    if (a == NULL || b == NULL) {
        printf("Не хватило памяти.\n");
        free(a);
        free(b);
        free_Stack(&q);
        return 1;
    }

    for (int i = 0; i < n; i++) {
                a[i] = pop(&q);
            }
            for (int i = 0; i < n / 2; i++) {
                int temp = a[i];
                a[i] = a[n - 1 - i];
                a[n - 1 - i] = temp;
            }
    memcpy(b, a, n * sizeof(int));

    double ts = time_spent(insertion_sort, a, n);
    double tq = time_spent(merge_sort, b, n);

    printf("Количество чисел: %d\n", n);
    printf("Сортировка вставками: %f секунд\n", ts);
    printf("Сортировка слиянием: %f секунд\n", tq);

    free(a);
    free(b);
    free_Stack(&q);
    return 0;
}