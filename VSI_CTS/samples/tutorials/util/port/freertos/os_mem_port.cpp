#include "os_mem_port.h"
#include "FREERTOS.h"
#include <string.h>

void* os_mem_malloc(size_t size)
{
    return pvPortMalloc(size);
}

void* os_mem_realloc(void* ptr, size_t old_size, size_t new_size)
{
    if (new_size == 0) {
        vPortFree(ptr);
        return NULL;
    }

    if (ptr == NULL) {
        return pvPortMalloc(new_size);
    }


    void* new_ptr = pvPortMalloc(new_size);
    if (new_ptr == NULL) {
        return NULL;
    }

    memcpy(new_ptr, ptr, old_size < new_size ? old_size : new_size);

    vPortFree(ptr);

    return new_ptr;
}

void os_mem_free(void* ptr)
{
    vPortFree(ptr);
}