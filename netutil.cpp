#include "netutil.h"
#include <unistd.h>
#include <errno.h>
#include <stdint.h>
#include <sys/socket.h>

ssize_t send_all(int sock, const void *buf, size_t len)
{
    const uint8_t *p = (const uint8_t *)buf;
    size_t left = len;
    while (left > 0)
    {
        ssize_t n = send(sock, p, left, 0);
        if (n <= 0)
        {
            if (errno == EINTR)
                continue;
            return -1;
        }
        left -= n;
        p += n;
    }
    return len;
}

ssize_t recv_all(int sock, void *buf, size_t len)
{
    uint8_t *p = (uint8_t *)buf;
    size_t left = len;
    while (left > 0)
    {
        ssize_t n = recv(sock, p, left, 0);
        if (n < 0)
        {
            if (errno == EINTR)
                continue;
            return -1;
        }
        if (n == 0)
            return len - left;
        left -= n;
        p += n;
    }
    return len;
}
