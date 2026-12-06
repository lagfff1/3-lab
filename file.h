#ifndef FILE_H
#define FILE_H
#include "stack.h"
#include <stdio.h>


int file_read_results(const char *filename, Stack *original, Stack *sorted);
int file_write_results(const char *filename, Stack *original);
int append_file_results(const char *filename, Stack *sorted);

#endif