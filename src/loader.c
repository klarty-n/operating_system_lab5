#include "loader.h"

#include <dlfcn.h>
#include <stdio.h>
#include <string.h>

_Static_assert(sizeof(DerivativeFunction) == sizeof(void *), "Unsupported function pointer representation");
_Static_assert(sizeof(GCFFunction) == sizeof(void *), "Unsupported function pointer representation");

static int close_handle(void *handle)
{
    if (dlclose(handle) != 0) {
        const char *error = dlerror();
        fprintf(stderr, "dlclose: %s\n", error != NULL ? error : "unknown error");
        return -1;
    }
    return 0;
}

static int reject_library(void **handle)
{
    if (close_handle(*handle) != 0)
        fprintf(stderr, "Failed to release rejected library\n");
    *handle = NULL;
    return -1;
}

static int load(const char *path, int implementation, void **handle, Functions *functions)
{
    *handle = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (*handle == NULL) {
        const char *error = dlerror();
        fprintf(stderr, "dlopen(%s): %s\n", path, error != NULL ? error : "unknown error");
        return -1;
    }

    dlerror();
    void *derivative = dlsym(*handle, "Derivative");
    const char *error = dlerror();
    if (error != NULL) {
        fprintf(stderr, "dlsym(Derivative): %s\n", error);
        return reject_library(handle);
    }

    dlerror();
    void *gcf = dlsym(*handle, "GCF");
    error = dlerror();
    if (error != NULL) {
        fprintf(stderr, "dlsym(GCF): %s\n", error);
        return reject_library(handle);
    }
    if (derivative == NULL || gcf == NULL) {
        fprintf(stderr, "Required function has a null address\n");
        return reject_library(handle);
    }

    memcpy(&functions->derivative, &derivative, sizeof(derivative));
    memcpy(&functions->gcf, &gcf, sizeof(gcf));
    functions->implementation = implementation;
    return 0;
}

int library_open(Library *library, const char *first, const char *second)
{
    *library = (Library){0};
    library->paths[0] = first;
    library->paths[1] = second;
    return load(first, 1, &library->handle, &library->functions);
}

int library_switch(void *context)
{
    Library *library = context;
    int next = library->functions.implementation == 1 ? 2 : 1;
    void *candidate_handle = NULL;
    Functions candidate = {0};

    if (load(library->paths[next - 1], next, &candidate_handle, &candidate) != 0)
        return 1;

    if (close_handle(library->handle) != 0) {
        if (close_handle(candidate_handle) != 0)
            fprintf(stderr, "Failed to release replacement library\n");
        return -1;
    }

    library->handle = candidate_handle;
    library->functions = candidate;
    return 0;
}

int library_close(Library *library)
{
    if (library->handle == NULL)
        return 0;
    int status = close_handle(library->handle);
    library->handle = NULL;
    library->functions = (Functions){0};
    return status;
}
