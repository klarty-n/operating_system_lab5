#include "cli.h"
#include "loader.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    const char *first = "./libimplementation1.so";
    const char *second = "./libimplementation2.so";
    if (argc != 1 && argc != 3) {
        fprintf(stderr, "Usage: %s [relative_library1 relative_library2]\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (argc == 3) {
        first = argv[1];
        second = argv[2];
    }
    if (*first == '\0' || *second == '\0' || *first == '/' || *second == '/') {
        fprintf(stderr, "Library paths must be nonempty relative paths\n");
        return EXIT_FAILURE;
    }

    Library library;
    if (library_open(&library, first, second) != 0)
        return EXIT_FAILURE;

    int status = run_cli("Explicit runtime loading", &library.functions,library_switch, &library);
    if (library_close(&library) != 0)
        status = -1;
    return status == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
