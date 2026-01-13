#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include <stddef.h>

int get_file_content(const char *path, char **content, size_t *length);
const char *get_mime_type(const char *path);

#endif
