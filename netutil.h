#ifndef NETUTIL_H
#define NETUTIL_H

#include <stddef.h>
#include <sys/types.h>

ssize_t send_all(int sock, const void *buf, size_t len);

ssize_t recv_all(int sock, void *buf, size_t len);

#endif
