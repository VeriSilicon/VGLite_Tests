#include "os_fs_port.h"
#include "os_mem_port.h"
#include "FREERTOS.h"
#include "task.h"
#include "diskio.h"

FATFS f_fs;

int os_mountFileSys()
{
    FRESULT ret;

    ret = f_mount(&f_fs, "0:/", 1);

    if (ret != FR_OK)
    {
        printf("Mount failed. \n");
        return 1;
    }

    return 0;
}

void os_unmountFileSys()
{
    f_unmount("0:/");
}

int os_fileLength(FILE_ptr fptr)
{
    return f_size(fptr);
}

int os_openFile(const char* FName, const char* Mode, FILE_ptr* fileHandle)
{
    FILE_ptr fptr = (FILE_ptr)MALLOC(sizeof(FIL));
    FRESULT ret;
    BYTE ff_mode = 0;

    memset(fptr, 0, sizeof(FIL));

    if(Mode == NULL)
    {
        return 0;
    }

    if(strstr(Mode, "r"))
    {
        ff_mode |= FA_READ;
        if(!strstr(Mode, "+"))
        {
            ff_mode |= FA_OPEN_EXISTING;
        }
    }

    if(strstr(Mode, "w"))
    {
        ff_mode |= (FA_WRITE | FA_CREATE_ALWAYS);
    }

    if(strstr(Mode, "a"))
    {
        ff_mode |= (FA_WRITE | FA_OPEN_ALWAYS);
    }

    if(strstr(Mode, "+"))
    {
        ff_mode |= (FA_READ | FA_WRITE);
    }

    if(strstr(Mode, "b"))
    {

    }

    ret = f_open(fptr, FName, ff_mode);
    if (ret != FR_OK)
    {
        fprintf(stderr, "Can not open file: %s\n", FName);
        return 0;
    }

    *fileHandle = fptr;

    return 1;
}

void os_closeFile(FILE_ptr* fptr)
{
    FREE(*fptr);
    f_close(*fptr);
    *fptr = NULL;
}

char* os_fgetsFile(char* buf, size_t len, FILE_ptr fptr)
{
    return f_gets(buf, len, fptr);
}

size_t os_readFile(void* buf, size_t len, size_t count, FILE_ptr fptr)
{
    size_t sz = 0;

    if(len == 0 || count == 0)
    {
        return 0;
    }

    if(count > SIZE_MAX / len)
    {
        //error: overflow
        return 0;
    }

    f_read(fptr, buf, len*count, &sz);

    return (size_t)(sz / len);
}

size_t os_writeFile(void* buf, size_t len, size_t nmemb, FILE_ptr fptr)
{
    size_t bwt = 0, bw = 0;

    if(len * nmemb > SIZE_MAX)
    {
        //error: overflow
        return 0;
    }

    bwt = len * nmemb;

    f_write(fptr, buf, bwt, &bw);

    return (size_t)(bw / len);
}

int os_filePutc(int _char, FILE_ptr fptr)
{
    return f_putc((TCHAR)_char, fptr);
}

int os_fileGetc(FILE_ptr fptr)
{
    unsigned char ch;
    size_t sz = 0;

    f_read(fptr, &ch, 1, &sz);

    return (int)ch;
}

int os_fileEof(FILE_ptr fptr)
{
    return f_eof(fptr);
}

int os_fileFlush(FILE_ptr fptr)
{
    return f_sync(fptr);
}

int os_fileTell(FILE_ptr fptr)
{
   return f_tell(fptr);
}

int os_fileSeekset(FILE_ptr fptr, long pos)
{
    return f_lseek(fptr, pos);
}

int os_fileSeekcur(FILE_ptr fptr, long pos)
{
    return f_lseek(fptr, pos + f_tell(fptr));
}

int os_fileRemove(const char* FName)
{
    return f_unlink(FName);
}
