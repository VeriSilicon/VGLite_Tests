#include "os_fs_port.h"

int os_mountFileSys()
{
    /* TODO */
    return 0;
}

void os_unmountFileSys()
{
    /* TODO */
}

int os_fileLength(FILE_ptr fptr)
{
    /* TODO */
    return 0;
}

int os_openFile(const char* FName, const char* Mode, FILE_ptr* fileHandle)
{
    /* TODO */
    return 1;
}

void os_closeFile(FILE_ptr* fptr)
{
    /* TODO */
    *fptr = NULL;
}

char* os_fgetsFile(char* buf, size_t len, FILE_ptr fptr)
{
    /* TODO */
    return NULL;
}

size_t os_readFile(void* buf, size_t len, size_t count, FILE_ptr fptr)
{
    /* TODO */
    return 0;
}

size_t os_writeFile(void* buf, size_t len, size_t nmemb, FILE_ptr fptr)
{
    /* TODO */
    return 0;
}

int os_filePutc(int _char, FILE_ptr fptr)
{
    /* TODO */
    return 0;
}

int os_fileGetc(FILE_ptr fptr)
{
    /* TODO */
    return 0;
}

int os_fileEof(FILE_ptr fptr)
{
    /* TODO */
    return 0;
}

int os_fileFlush(FILE_ptr fptr)
{
    /* TODO */
    return 0;
}

int os_fileTell(FILE_ptr fptr)
{
    /* TODO */
    return 0;
}

int os_fileSeekset(FILE_ptr fptr, long pos)
{
    /* TODO */
    return 0;
}

int os_fileSeekcur(FILE_ptr fptr, long pos)
{
    /* TODO */
    return 0;
}

int os_fileRemove(const char* FName)
{
    /* TODO */
    return 0;
}
