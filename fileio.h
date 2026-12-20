#ifndef FILEIO_H
#define FILEIO_H

#include "stack.h"
#include <stdio.h>

int file_reading(char *filename, char **first, char **second);
int file_appending(char *filename, Stack *stack,char *message);
int parse_line(char *line, Stack *s);
char *read_line(FILE *f);

#endif