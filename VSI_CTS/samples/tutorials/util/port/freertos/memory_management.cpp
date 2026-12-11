#if defined(FREERTOS)
#include "memory_management.h"

void *operator new(size_t size)
{
    void *ptr = pvPortMalloc(size);
    if (ptr == NULL)
    {
        throw std::bad_alloc();
    }
    return ptr;
}

void operator delete(void* ptr) noexcept
{
    vPortFree(ptr);
}
#endif
