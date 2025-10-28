#ifndef MY_FUNCS_H
#define MY_FUNCS_H


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>                          // For open and O_RDONLY
#include <unistd.h>                         // For read and close
#include <stdarg.h>                         // For variable number of arguments.
#include "ansi-color-codes.h"               // Cool color constants :D
#include <time.h>
#include <errno.h>


/* Add to Makefile to offer the option to define "DEBUG_ENABLED" constant
# Add a flag for debugging: make DEBUG=1
ifeq ($(DEBUG),1)
    FLAGS += -DDEBUG_ENABLED
endif
*/

#define GB 1073741824   // 1 GB = 2^30 = 1024*1024*1024 = 1,073,741,824
#define MB 1048576      // 1 MB = 2^20 = 1024*1024

#define BUFF_SIZE 1024
#define TMP_CSV_NAME "tmp.csv"


#define print_error(format, ...) _print_error_internal(__FILE__, __LINE__, format, ##__VA_ARGS__)

// Macro wrappers to capture file & line automatically
#define MyMalloc(size)          _MyMalloc_internal(size, __FILE__, __LINE__)
#define MyCalloc(count, size)   _MyCalloc_internal(count, size, __FILE__, __LINE__)
#define MyRealloc(ptr, size)    _MyRealloc_internal(ptr, size, __FILE__, __LINE__)

// Works only for a statically allocated array and is defined in the same translation unit, i.e. not passed as a pointer or declared extern
#define ARRAY_LEN(x) (sizeof(x) / sizeof((x)[0]))


void print_all_colors();
void _print_error_internal(const char *file, int line, const char *format, ...);

void print_info(const char *format, ...);
void print_debug(const char *format, ...);
void print_warn(const char *format, ...);
void print_before_done(const char *format, ...);
void print_done();
void print_fail();
void print_barrier(char c);

void *_MyMalloc_internal(size_t size, const char *file, int line);
void *_MyCalloc_internal(size_t count, size_t size, const char *file, int line);
void *_MyRealloc_internal(void *ptr, size_t size, const char *file, int line);

int getRandIntInRange(int lowerLimit, int upperLimit);
long int convertFormatToBytes(const char *input);
void fillWithPattern(char *buff, ssize_t buff_size, const char *pattern, ssize_t pattern_size);

double calculate_throughput_MB_s(long int size, double time);
double calculate_throughput_GB_s(long int size, double time);

char **split_string(const char *buff, int buff_len, const char delim);
char *int_to_string(int x);
void strcat_int(char *buffer, int x);

int get_string_array_size(char **str_array);
void print_string_array(char **str_array);
void free_string_array(char **str_array);

void print_histogram(int *array, int length);

void checkAndReplaceCSVHeaders(const char *filename, ...);
void append_csv(const char *filename, const char *format, ...);
int write_csv_bulk(const char* filename, size_t count, int columns, ...);


#endif