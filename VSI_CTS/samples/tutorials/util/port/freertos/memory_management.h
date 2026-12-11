#ifndef MEMORY_MANAGEMENT_H

#ifdef __cplusplus

#include <iostream>
#include <stddef.h>
#include "FREERTOS.h"

void *operator new(size_t size);
void operator delete(void* ptr) noexcept;

#endif

#endif
