#include "server.h"
#include "threadpool.h"
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

static threadpool_t *pool = NULL;

void handle_signal(int sig) {
    if (sig == SIGINT && pool != NULL) {
        write(1, "\nStopping server...\n", 20);
        threadpool_destroy(pool);
        exit(0);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int port = atoi(argv[1]);
    if (port <= 0 || port > 65535) {
        fprintf(stderr, "Invalid port\n");
        return EXIT_FAILURE;
    }

    signal(SIGINT, handle_signal);

    pool = threadpool_create(10, 100);
    if (pool == NULL) {
        fprintf(stderr, "Failed to create thread pool\n");
        return EXIT_FAILURE;
    }

    server_start(port, pool);

    threadpool_destroy(pool);
    return 0;
}
