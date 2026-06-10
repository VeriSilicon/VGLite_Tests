#include "os_util_port.h"

long long os_get_time_millis(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (long long)(tv.tv_sec * 1000 + (tv.tv_usec / 1000));
}