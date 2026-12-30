#ifndef STACK_SCAN_H
#define STACK_SCAN_H

#include <stdint.h>
#include <stdbool.h>

/*
 * Representerar ett minnesintervall.
 *
 * start: första adressen i intervallet.
 * end: första adressen efter intervallet.
 */
typedef struct {
    uintptr_t start;
    uintptr_t end;
} memory_range_t;

// https://gcc.gnu.org/onlinedocs/gcc-8.3.0/gcc/Return-Address.html

/*
 * Kontrollerar om en kandidat motsvarar
 * ett giltigt objekt i GC-heapen.
 *
 * Returnerar true om kandidaten ska
 * behandlas som en möjlig rot.
 */
typedef bool (*root_validator_t)(
    uintptr_t candidate,
    void *context
);

// https://www.geeksforgeeks.org/c/callbacks-in-c/

/*
 * Anropas när stackskannaren hittar
 * en möjlig rot.
 *
 * candidate: adressvärdet som hittades.
 */
typedef void (*root_callback_t)(
    uintptr_t candidate,
    uintptr_t location
);


/*
 * Skannar den aktuella trådens stack
 * efter möjliga GC-rötter.
 *
 * heap: adressintervallet för GC-heapen.
 * validator: kontrollerar giltiga allokeringar.
 * callback: tar emot möjliga rötter.
 * context: skickas vidare till funktionerna.
 */
void scan_stack(
    memory_range_t heap,
    root_validator_t validator,
    root_callback_t callback,
    void *context
);

// https://sourceware.org/gdb/current/onlinedocs/gdb.html/Memory.html
// https://www.man7.org/linux//man-pages/man3/setjmp.3.html
// https://sourceware.org/gdb/current/onlinedocs/gdb.html/Frame-Info.html

#endif