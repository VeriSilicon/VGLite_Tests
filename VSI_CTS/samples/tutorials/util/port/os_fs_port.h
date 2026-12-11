#ifndef OS_FS_PORT_H
#define OS_FS_PORT_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(__XILINX_BSP__) || defined(USE_FATFS)
#include "ff.h"
typedef FIL* FILE_ptr;
#else
typedef FILE* FILE_ptr;
#endif

#ifndef FSAPI
#  if defined(_WIN32) && !defined(__SCITECH_SNAP__)
#    define FSAPI    __declspec(dllexport)
#  else
#    define FSAPI
#  endif
#endif

#if defined(_WIN32) && !defined(_WIN32_WCE) && !defined(__SCITECH_SNAP__)
/* Win32 but not WinCE */
#   define FSAPI_APIENTRY __stdcall
#else
#   define FSAPI_APIENTRY
#endif

FSAPI int    FSAPI_APIENTRY os_openFile(const char* FName, const char* Mode, FILE_ptr* fileHandle);
FSAPI void   FSAPI_APIENTRY os_closeFile(FILE_ptr* fptr);
FSAPI size_t FSAPI_APIENTRY os_readFile(void* buf, size_t len, size_t count, FILE_ptr fptr);
FSAPI size_t FSAPI_APIENTRY os_writeFile(void* buf, size_t len, size_t nmemb, FILE_ptr fptr);
FSAPI int    FSAPI_APIENTRY os_filePutc(int _char, FILE_ptr fptr);
FSAPI int    FSAPI_APIENTRY os_fileGetc(FILE_ptr fptr);
FSAPI int    FSAPI_APIENTRY os_fileLength(FILE_ptr pointer);
FSAPI char*  FSAPI_APIENTRY os_fgetsFile(char* buf, size_t len, FILE_ptr fptr);
FSAPI int    FSAPI_APIENTRY os_fileEof(FILE_ptr fptr);
FSAPI int    FSAPI_APIENTRY os_fileFlush(FILE_ptr fptr);
FSAPI int    FSAPI_APIENTRY os_fileTell(FILE_ptr fptr);
FSAPI int    FSAPI_APIENTRY os_fileSeekset(FILE_ptr fptr, long pos);
FSAPI int    FSAPI_APIENTRY os_fileSeekcur(FILE_ptr fptr, long pos);
FSAPI int    FSAPI_APIENTRY os_fileRemove(const char* FName);

#define FILEOPEN(name, mode, fptr_ptr)     os_openFile((name), (mode), (fptr_ptr))
#define FILECLOSE(fptr_ptr)                os_closeFile(fptr_ptr)
#define FILEREAD(buf, len, count, fptr)    os_readFile((buf), (len), (count), (fptr))
#define FILEWRITE(buf, len, nmemb, fptr)   os_writeFile((buf), (len), (nmemb), (fptr))
#define FILEPUTC(_char, fptr)              os_filePutc((_char), (fptr))
#define FILEGETC(fptr)                     os_fileGetc(fptr)
#define FILEGETS(buf, len, fptr)           os_fgetsFile((buf), (len), (fptr))
#define FILELENGTH(fptr)                   os_fileLength(fptr)
#define FILETELL(fptr)                     os_fileTell(fptr)
#define FILESEEKSET(fptr, pos)             os_fileSeekset((fptr), (pos))
#define FILESEEKCUR(fptr, pos)             os_fileSeekcur((fptr), (pos))
#define FILEFLUSH(fptr)                    os_fileFlush(fptr)
#define FILEEOF(fptr)                      os_fileEof(fptr)
#define FILEREMOVE(name)                   os_fileRemove(name)

#if defined (FREERTOS)
int    os_mountFileSys();
void   os_unmountFileSys();
#define FILEMOUNT()                        os_mountFileSys()
#define FILEUNMOUNT()                      os_unmountFileSys()
#define FILEPRINTF(fmt, ...)               printf(fmt, ##__VA_ARGS__)
#else
#define FILEMOUNT()
#define FILEUNMOUNT()
#define FILEPRINTF(fmt, ...)               fprintf(stderr, fmt, ##__VA_ARGS__)
#endif

#ifdef __cplusplus
}
#endif

#endif
