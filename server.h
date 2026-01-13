#ifndef SERVER_H
#define SERVER_H

#include "threadpool.h"

void server_start(int port, threadpool_t *pool);

#endif
