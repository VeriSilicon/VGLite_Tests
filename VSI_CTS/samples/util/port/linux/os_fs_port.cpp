#include "os_fs_port.h"

int os_fileLength(FILE_ptr fptr)
{
    fseek(fptr, 0, SEEK_END);
    int length = ftell(fptr);
    fseek(fptr, 0, SEEK_SET);
    return length;
}

int os_openFile(const char* FName, const char* Mode, FILE_ptr* fileHandle)
{
    FILE_ptr fptr = fopen(FName, Mode);

    if (fptr == NULL)
    {
        fprintf(stderr, "Can not open file: %s\n", FName);
        return 0;
    }

    *fileHandle = fptr;

    return 1;
}

void os_closeFile(FILE_ptr* fptr)
{
    fclose(*fptr);
    *fptr = NULL;
}

size_t os_readFile(void* buf, size_t len, size_t count, FILE_ptr fptr)
{
    return fread(buf, len, count, fptr);
}

size_t os_writeFile(void* buf, size_t len, size_t nmemb, FILE_ptr fptr)
{
    return fwrite(buf, len, nmemb, fptr);
}

int os_filePutc(int _char, FILE_ptr fptr)
{
    return putc(_char, fptr);
}

int os_fileGetc(FILE_ptr fptr)
{
    return getc(fptr);
}

char* os_fgetsFile(char* buf, size_t len, FILE_ptr fptr)
{
    return fgets(buf, len, fptr);
}

int os_fileEof(FILE_ptr fptr)
{
    return feof(fptr);
}

int os_fileFlush(FILE_ptr fptr)
{
    return fflush(fptr);
}

int os_fileTell(FILE_ptr fptr)
{
    return ftell(fptr);
}

int os_fileSeekset(FILE_ptr fptr, long pos)
{
    return fseek(fptr, pos, SEEK_SET);
}

int os_fileSeekcur(FILE_ptr fptr, long pos)
{
    return fseek(fptr, pos, SEEK_CUR);
}

int os_fileRemove(const char* FName)
{
    return remove(FName);
}