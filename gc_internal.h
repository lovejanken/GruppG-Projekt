#ifndef GC_INTERNAL_H
#define GC_INTERNAL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "gc.h"

#define PAGE_SIZE 2048
#define ALIGNMENT 16

typedef struct page {
    //Adress för var pagen börjar
    char *start;
    //Bump pointer, pekar på första lediga byten på vår page
    char *bump;
    //Flagga om pagen används eller är passiv.
    bool is_active;
    //Flagga om en osäker pekare pekar på pagen
    bool is_unsafe;
} page_t;

struct heap {
    //Minnesadressen för heapen
    char *memory;
    //Storleken på minnet
    size_t total_size;

    //Array av våra pages
    page_t *pages;
    //Hur många pages vi har
    size_t num_pages;

    uint8_t *alloc_map;
    size_t alloc_map_size;

    bool unsafe_stack;
    float gc_threshold;
};

bool is_allocated_bit(heap_t *h, void *ptr);
void clear_alloc_bit(heap_t *h, void *ptr);
void set_alloc_bit(heap_t *h, void *ptr);

#endif