
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
#include "stack_scan.h"

extern char **environ;

memory_range_t get_stack_range(void) {

    uintptr_t frame = (uintptr_t) __builtin_frame_address(0);

    uintptr_t environment = (uintptr_t) environ;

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


void print_memory_range(memory_range_t range)
{
    uintptr_t address = range.start;

    while (address < range.end &&
           range.end - address >= sizeof(uintptr_t))
    {
        uintptr_t value;

        memcpy(
            &value,
            (const void *)address,
            sizeof(value)
        );

        printf(
            "Address: 0x%" PRIxPTR
            " | Value: 0x%" PRIxPTR "\n",
            address,
            value
        );

        address += sizeof(uintptr_t);
    }
}

int main(void)
{
    memory_range_t range = get_stack_range();

    print_memory_range(range);

    return 0;
}