#ifndef LAB5_CLI_H
#define LAB5_CLI_H

#include "contracts.h"

typedef int (*SwitchFunction)(void *context);

int run_cli(const char *mode, Functions *functions, SwitchFunction switch_library, void *context);

#endif
