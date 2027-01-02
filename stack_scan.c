#include "stack_scan.h"
#include <stdio.h>
#include <setjmp.h>

#define Dump_registers() \
    jmp_buf env; \ 
    if (setjmp(env)) abort(); // om makrot ska användas så måste det namnet reserveras för att undvika namnkonflikter


extern char **environ;

memory_range_t get_stack_range(void) { // ger oss ett span på den aktuella stack-framen, det är en approximation, saker kan missas
    
    uintptr_t frame = __builtin_frame_address(0); // ger oss början på stack frame:en i get_stack_range

    uintptr_t environment = (uintptr_t) environ; // ger oss den andra gränsen på stacken

    memory_range_t range;

    if (frame < environment) {
        range.start = frame;
        range.end = environment;
    }
    else {
        range.start = environment;
        range.end = frame;
    }

    return range;
}

static bool is_heap_candidate(uintptr_t candidate, memory_range_t heap_range) {
    return candidate >= heap_range.start && candidate < heap_range.end; // är vi i heapens range?
}

// static bool is_aligned(uintptr_t address) // Om interna pekare stöds är nog den här inte till någon nytta eftersom den tar bort för mycket
// {
//     return (address & 7) == 0; // bitwise AND, kollar om de 3 sista bitsen alla == 0
// }

void scan_memory_range(memory_range_t stack, memory_range_t heap_range, root_callback_t callback, void *context) { // antar att alla sparade adresser är maskinordsjusterat (8 bytes på 64-bit system)
    uintptr_t address = stack.start;

    while (address < stack.end && stack.end - address >= sizeof(uintptr_t)) {
        uintptr_t value;

        memcpy(&value, (const void *)address, sizeof(value));

        if (is_heap_candidate(value, heap_range) && callback != NULL) {
            callback(value, context);
        }

        address += sizeof(uintptr_t);
    }
}

void scan_stack(memory_range_t heap, root_callback_t callback, void *context) {
    Dump_registers(); // spara registertillstånd

    memory_range_t register_range = {
        .start = (uintptr_t)(void *) &env,
        .end =  (uintptr_t)(void *) &env + sizeof(env)
    }; // ta fram dess range för skanning

    scan_memory_range(register_range, heap, callback, context); // skanna register range

    memory_range_t stack_range = get_stack_range(); 

    scan_memory_range(stack_range, heap, callback, context); // skanna stack;

}