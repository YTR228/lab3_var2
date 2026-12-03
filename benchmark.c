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
        printf("Ошибка открытия файла\n");
        return 1;
    }

    char *line = read_line(in);

    if (fclose(in) != 0) {
        printf("Ошибка закрытия файла");
        free(line);
        return 1;
    }
    if (line == NULL) {
        printf("Файл пустой.\n");
        return 1;
    }

    Stack q;
    init_Stack(&q, 1);
    int n = parse_line(line, &q);
    free(line);

    if (n <= 0) {
        printf("Ошибка: не удалось прочитать числа из файла.\n");
        free_Stack(&q);
        return 1;
    }

    /* Создаем две копии стека для честного сравнения сортировок */
    Stack s1, s2;
    init_Stack(&s1, n);
    init_Stack(&s2, n);

    copy_stack(&q, &s1);
    copy_stack(&q, &s2);
    /* Замеряем время работы сортировок на стеках */
    double ts = time_spent(stack_insertion_sort, &s1);
    double tq = time_spent(stack_merge_sort, &s2);

    printf("Количество чисел: %d\n", n);
    printf("Сортировка вставками: %f секунд\n", ts);
    printf("Сортировка слиянием: %f секунд\n", tq);

    free_Stack(&s1);
    free_Stack(&s2);
    free_Stack(&q);
    return 0;
}
