#ifndef LAB5_LOADER_H
#define LAB5_LOADER_H

#include "contracts.h"

typedef struct {
    void *handle;
    Functions functions;
    const char *paths[2];
} Library;

int library_open(Library *library, const char *first, const char *second);
int library_switch(void *context);
int library_close(Library *library);

#endif
