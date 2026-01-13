#include "file_handler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int get_file_content(const char *path, char **content, size_t *length) {
    if (path == NULL || content == NULL || length == NULL) {
        return -1;
    }

    if (strstr(path, "..")) {
        return -1;
    }

    char full_path[512];
    snprintf(full_path, sizeof(full_path), ".%s", path);

    FILE *f = fopen(full_path, "rb");
    if (f == NULL) {
        return -1;
    }

    fseek(f, 0, SEEK_END);
    long fsize = ftell(f);
    fseek(f, 0, SEEK_SET);

    if (fsize < 0) {
        fclose(f);
        return -1;
    }

    *content = malloc(fsize + 1);
    if (*content == NULL) {
        fclose(f);
        return -1;
    }

    if (fread(*content, 1, fsize, f) != (size_t)fsize) {
        free(*content);
        fclose(f);
        return -1;
    }

    (*content)[fsize] = 0;
    *length = fsize;
    fclose(f);

    return 0;
}

const char *get_mime_type(const char *path) {
    const char *dot = strrchr(path, '.');
    if (!dot) return "text/plain";
    if (strcmp(dot, ".html") == 0) return "text/html";
    if (strcmp(dot, ".css") == 0) return "text/css";
    if (strcmp(dot, ".js") == 0) return "application/javascript";
    if (strcmp(dot, ".png") == 0) return "image/png";
    if (strcmp(dot, ".jpg") == 0) return "image/jpeg";
    if (strcmp(dot, ".jpeg") == 0) return "image/jpeg";
    if (strcmp(dot, ".gif") == 0) return "image/gif";
    return "text/plain";
}
