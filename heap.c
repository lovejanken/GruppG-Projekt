/*
Love och Vidar jobbar hårt i denna. Undvik att röra pga
merge problem. Gör egna filer så binder vi ihop allt i gc.c i slutet.
*/
#include "gc_internal.h"
#include <stdlib.h>
#include <string.h>

static size_t page_remaining(page_t *p) {
    char *start_address = p->start;
    char *end_address = start_address + PAGE_SIZE;
    size_t remaining = end_address - p->bump;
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
    h->unsafe_stack = unsafe_stack;
    h->gc_threshold = gc_threshold;

    return h;
}

void h_delete(heap_t *h) {
    free(h->pages);
    free(h->alloc_map);
    free(h->memory);
    free(h);
}

size_t h_used(heap_t *h) {
    page_t *page_array = h->pages;
    size_t total_used = 0;
    for (size_t i = 0; i < h->num_pages; i++) {
        total_used += page_array[i].bump - page_array[i].start;
    }

    return total_used;
}

size_t h_avail(heap_t *h) {
    size_t available = h->total_size - h_used(h);
    return available;
}

void set_alloc_bit(heap_t *h, void *ptr) {
    size_t offset = (char *) ptr - h->memory;
    size_t bit_index = offset / ALIGNMENT;

    size_t byte_index = bit_index / 8;
    size_t bit_offset = bit_index % 8;

    //Byter rätt bit till 1
    h->alloc_map[byte_index] |= (1 << bit_offset);
    return;
}

void clear_alloc_bit(heap_t *h, void *ptr) {
    size_t offset = (char *) ptr - h->memory;
    size_t bit_index = offset / ALIGNMENT;

    size_t byte_index = bit_index / 8;
    size_t bit_offset = bit_index % 8;

    //Byter rätt bit till 0
    h->alloc_map[byte_index] &= ~(1 << bit_offset);
    return;
}

bool is_allocated_bit(heap_t *h, void *ptr) {
    size_t offset = (char *) ptr - h->memory;
    size_t bit_index = offset / ALIGNMENT;

    size_t byte_index = bit_index / 8;
    size_t bit_offset = bit_index % 8;

    //Kollar om vår bit är en 1a.
    return (h->alloc_map[byte_index] & (1 << bit_offset)) != 0;
}

void *h_alloc_raw(heap_t *h, size_t bytes) {
    if (h == NULL || bytes < 1) {
        return NULL;
    }

    //Runda upp till en valid multipel av alignment, 8 är för headern.
    size_t total_size = ((8 + bytes + ALIGNMENT - 1) / ALIGNMENT) * ALIGNMENT;
    if (total_size > PAGE_SIZE) {
        return NULL;
    }

    page_t *current_page = NULL;
    page_t *page_array = h->pages;
    char *address = NULL;
    for (size_t i = 0; i < h->num_pages; i++) {
        current_page = &page_array[i];
        if (current_page->is_active) {
            size_t remaining = page_remaining(current_page);
            if (remaining >= total_size) {
                address = current_page->bump;
                break;
            }
        }
    }

    if (address == NULL) {
        for (size_t i = 0; i < h->num_pages; i++) {
            current_page = &page_array[i];
            if (!current_page->is_active) {
                current_page->is_active = true;
                current_page->bump = current_page->start;
                address = current_page->bump;
                break;
            }
        }
    }

    if (address == NULL) {
        return NULL;
        //HÄR SKA SKRÄPRENSAREN AKTIVERAS EGENTLIGEN OCH SEN SKA MAN FÖRSÖKA HITTA SIDA IGEN
    }

    uint64_t *header = (uint64_t *) address;

    //HÄR SÄTTER MAN VAD HEADERN SKA INNEHÅLLA FÖR INFORMATION, JUST NU BARA ANTAL BYTES
    //OBJEKTET TAR UPP, VI FÅR KOMMA ÖVERENS OM NÅGOT KONKRET
    *header = bytes;
    char *object_address = address + 8;

    //Nollsätter minnet, likt calloc för att undvika skräpdata.
    memset(object_address, 0, bytes);
    current_page->bump += total_size;
    set_alloc_bit(h, object_address);
    return object_address;
}