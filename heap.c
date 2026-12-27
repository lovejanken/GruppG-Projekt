/*
Love och Vidar jobbar hårt i denna. Undvik att röra pga
merge problem. Gör egna filer så binder vi ihop allt i gc.c i slutet.
*/
#include "gc_internal.h";
#include <stdlib.h>;

static size_t page_remaining(page_t *p) {
    char *start_address = p->start;
    char *end_address = start_address + PAGE_SIZE;
    char remaining = end_address - p->bump;
    return remaining;
}

heap_t *h_init(size_t bytes, bool unsafe_stack, float gc_threshold) {
    //Allokera plats för själva heapstructen
    heap_t *h = calloc(1, sizeof(heap_t));
    //Allokera plats i minnet med bytes som storlek
    h->memory = calloc(1, bytes);
    h->total_size = bytes;
    h->num_pages = bytes / PAGE_SIZE;

    //Allokera alla våra pages
    h->pages = calloc(h->num_pages, sizeof(page_t));

    //Loopa igenom arrayen och ge värden till varje page
    for (int i = 0; i < h->num_pages; i++) {
        h->pages[i].start = h->memory + PAGE_SIZE * i;
        h->pages[i].bump = h->pages[i].start;
        h->pages[i].is_active = false;
        h->pages[i].is_unsafe = false;
    }

    size_t num_bits = bytes / ALIGNMENT;
    h->alloc_map_size = (num_bits + 7) / 8;
    h->alloc_map = calloc(h->alloc_map_size, sizeof(uint8_t));
}