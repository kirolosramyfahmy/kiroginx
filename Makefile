CC = gcc
CFLAGS = -Wall -Wextra -Werror -pedantic -std=c99 -g -D_POSIX_C_SOURCE=200809L
LDFLAGS = -pthread
OBJ = main.o server.o threadpool.o http.o file_handler.o
TARGET = kiroginx

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

re: clean all

.PHONY: all clean re
