#ifndef MYMALLOC_H
#define MYMALLOC_H

#include <stddef.h>

typedef struct block_header {
    size_t size;
    int free;
    struct block_header* next;
    struct block_header* prev;


} block_header;

void *my_malloc(size_t size);
void my_free(void *ptr);
void *my_calloc(size_t num, size_t size);
void *my_realloc(void *ptr, size_t new_size);
void print_heap(void);

#endif