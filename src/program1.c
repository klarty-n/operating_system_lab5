#include "cli.h"
#include "contracts.h"

#include <stdlib.h>

int main(void)
{
    Functions functions = {Derivative, GCF, 1};
    return run_cli("Link-time binding to a shared library", &functions,NULL, NULL) == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
