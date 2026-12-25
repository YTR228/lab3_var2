#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include "stack.h"

char *read_line(FILE *f) {
    size_t cap = 256, len = 0;
    char *buf = malloc(cap);
    if (buf == NULL) return NULL;

    int c;
    while ((c = fgetc(f)) != EOF && c != '\n') {
        if (len + 1 >= cap) {                 
            char *tmp = realloc(buf, cap * 2);
            if (tmp == NULL) { free(buf); return NULL; }
            buf = tmp;
            cap *= 2;
        }
        buf[len++] = (char)c;
    }
    if (c == EOF && len == 0) {               
        free(buf);
        return NULL;
    }
    buf[len] = '\0';
    return buf;
}

int file_reading(char *filename, char **first, char **second) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return 1;
    }
    *first = NULL;
    *second = NULL;
    char *line;

    while((line = read_line(file)) != NULL) {
        free(*first);
        *first = *second;
        *second = line;
    }

    int result = ferror(file) || !feof(file);

    if (fclose(file) != 0){
        free(*first);
        free(*second);
        *first = NULL;
        *second = NULL;
        return 1;
    }
    if (result != 0) {
        free(*first);
        free(*second);
        *first = NULL;
        *second = NULL;
    }
    return result;
    
}

int file_appending(char *filename, Stack *stack, char *message){
    if (filename == NULL || stack == NULL || message == NULL){
        return 1;
    }
    FILE *file = fopen(filename, "a");
    if (file == NULL){
        return 1;
    }
    int result = 0;

    if (message != NULL && fprintf(file, "%s", message)<0){
        result = 1;
    }
    Stack *temp = init_stack();
    if (temp == NULL) {
        fclose(file);
        return 1;
    }
    int size = stack_size(stack);

    for (int i = 0; i <size; i++){
        int value = pop(stack);

        if(fprintf(file, "%d ", value)<0){
            result = 1;
        }
        push(temp, value);
    }
    for (int i = 0; i <size; i++){
        push(stack, pop(temp));
    }
    if (fprintf(file, "\n") < 0){
        result = 1;
    }
    free_stack(temp);
    if (fclose(file) !=0){
        result = 1;
    }
    return result;
}

int parse_line(char *line, Stack *s) {
    Stack *temp = init_stack();
    if (temp == NULL) {
        return -1;
    }

    int count = 0;
    char *word = strtok(line, " \t\r\n");

    while (word != NULL) {
        char *end;
        errno = 0;
        long value = strtol(word, &end, 10);

        if (*end != '\0' || errno == ERANGE || value < INT_MIN || value > INT_MAX) {
            free_stack(temp);
            return -1;
        }

        push(temp, (int)value);
        count++;
        word = strtok(NULL, " \t\r\n");
    }

    while (!isEmpty(temp)) {
        push(s, pop(temp));
    }

    free_stack(temp);
    return count;
}



// const char *filename;
// char *const filename = "output.txt";
// const char *const filename = "output.txt";

