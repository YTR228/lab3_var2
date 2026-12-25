#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sorts.h"
#include "stack.h"
#include "fileio.h"
#include "timer.h"
#include "benchmark.h"

int run_benchmark(char *in_name,int *n, double *ts, double *tq) {
    FILE *in = fopen(in_name, "r");
    if (in == NULL) {

        return 1;
    }

    char *line = read_line(in);

    if (fclose(in) != 0) {

        free(line);
        return 1;
    }
    if (line == NULL) {

        return 1;
    }

    Stack *q = init_stack();
    if (q == NULL) {
        free(line);
        return 1;
    }
  
    *n = parse_line(line, q);
    free(line);

    if (*n <= 0) {
        free_stack(q);
        return 1;
    }

    /* создаем две копии стека для честного сравнения сортировок */
    Stack *s1 = init_stack() , *s2 = init_stack();

    if (s1 == NULL || s2 == NULL) {
        free_stack(s1);
        free_stack(s2);
        free_stack(q);
        return 1;
    }

    copy_stack(q, s1);
    copy_stack(q, s2);
    /* замеряем время работы сортировок на стеках */
    *ts = time_spent(stack_insertion_sort, s1);
    *tq = time_spent(stack_merge_sort, s2);

    free_stack(s1);
    free_stack(s2);
    free_stack(q);
    return 0;
}
