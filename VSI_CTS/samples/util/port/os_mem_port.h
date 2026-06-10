#ifndef OS_MEM_PORT_H
#define OS_MEM_PORT_H

#if defined (FREERTOS)
#include "memory_management.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdlib.h>

#ifndef MEMAPI
#  if defined(_WIN32) && !defined(__SCITECH_SNAP__)
#    define MEMAPI    __declspec(dllexport)
#  else
#    define MEMAPI
#  endif
#endif

#if defined(_WIN32) && !defined(_WIN32_WCE) && !defined(__SCITECH_SNAP__)
/* Win32 but not WinCE */
#   define MEMAPI_APIENTRY __stdcall
#else
#   define MEMAPI_APIENTRY
#endif

MEMAPI void* MEMAPI_APIENTRY os_mem_malloc(size_t size);
MEMAPI void* MEMAPI_APIENTRY os_mem_realloc(void* ptr, size_t old_size, size_t new_size);
MEMAPI void  MEMAPI_APIENTRY os_mem_free(void* ptr);

#define MALLOC(a)                          os_mem_malloc(a)
#define REALLOC(p,oldsz,newsz)             os_mem_realloc((p),(oldsz),(newsz))
#define FREE(a)                            os_mem_free(a)

#ifdef __cplusplus
}
#endif

#endif
