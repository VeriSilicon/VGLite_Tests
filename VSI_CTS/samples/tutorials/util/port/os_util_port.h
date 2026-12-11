#ifndef OS_UTIL_PORT_H
#define OS_UTIL_PORT_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdio.h>
#include <stdlib.h>
#ifdef __linux__
#include <sys/time.h>
#endif

#ifndef UTILAPI
#  if defined(_WIN32) && !defined(__SCITECH_SNAP__)
#    define UTILAPI    __declspec(dllexport)
#  else
#    define UTILAPI
#  endif
#endif

#if defined(_WIN32) && !defined(_WIN32_WCE) && !defined(__SCITECH_SNAP__)
    /* Win32 but not WinCE */
#   define UTILAPI_APIENTRY __stdcall
#else
#   define UTILAPI_APIENTRY
#endif

UTILAPI long long UTILAPI_APIENTRY os_get_time_millis(void);

#define GET_TIME_MILLIS()          os_get_time_millis()

#ifdef __cplusplus
}
#endif

#endif
