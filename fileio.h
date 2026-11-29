#ifndef FILEIO_H
#define FILEIO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include "stack.h"


int file_reading(char *filename);
int file_appending(char *filename, int *array_str,int size,char *message);
int parse_line(char *line, Stack *s);
char *read_line(FILE *f);

#endif