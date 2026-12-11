#include "os_mem_port.h"

void* os_mem_malloc(size_t size)
{
    return malloc(size);
}

void* os_mem_realloc(void* ptr, size_t old_size, size_t new_size)
{
    return realloc(ptr, new_size);
}

void os_mem_free(void* ptr)
{
    free(ptr);
}
