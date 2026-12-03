#include "cli.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

static char *skip_space(char *cursor)
{
    while (isspace((unsigned char)*cursor))
        ++cursor;
    return cursor;
}

static int read_integer(char **cursor, int *value)
{
    char *start = skip_space(*cursor);
    char *end = NULL;
    errno = 0;
    long number = strtol(start, &end, 10);
    if (start == end || errno == ERANGE || number < INT_MIN || number > INT_MAX || (*end != '\0' && !isspace((unsigned char)*end)))
        return -1;
    *value = (int)number;
    *cursor = end;
    return 0;
}

static int read_float(char **cursor, float *value)
{
    char *start = skip_space(*cursor);
    char *end = NULL;
    errno = 0;
    float number = strtof(start, &end);
    if (start == end || errno == ERANGE || !isfinite(number) || (*end != '\0' && !isspace((unsigned char)*end)))
        return -1;
    *value = number;
    *cursor = end;
    return 0;
}

static int process_line(char *line, Functions *functions, SwitchFunction switch_library, void *context)
{
    char *cursor = skip_space(line);
    if (*cursor == '\0')
        return 0;

    int command;
    if (read_integer(&cursor, &command) != 0) {
        fprintf(stderr, "Invalid command: expected 0, 1, or 2\n");
        return 0;
    }

    if (command == 0) {
        if (*skip_space(cursor) != '\0') {
            fprintf(stderr, "Command 0 takes no arguments\n");
        } else if (switch_library == NULL) {
            fprintf(stderr, "Switching is available only in program2\n");
        } else {
            int status = switch_library(context);
            if (status < 0)
                return -1;
            if (status == 0)
                printf("Switched to library %d.\n", functions->implementation);
            else
                fprintf(stderr, "Switch failed; library %d is still active\n",functions->implementation);
        }
        return 0;
    }

    if (command == 1) {
        float point, step;
        if (read_float(&cursor, &point) != 0 || read_float(&cursor, &step) != 0 || *skip_space(cursor) != '\0' || step == 0.0f) {
            fprintf(stderr, "Expected: 1 <finite A> <finite nonzero deltaX>\n");
            return 0;
        }
        errno = 0;
        float result = functions->derivative(point, step);
        if (errno != 0 || !isfinite(result)) {
            fprintf(stderr, "Derivative failed: %s.\n", errno != 0 ? strerror(errno) : "non-finite result");
            return 0;
        }
        printf("Derivative(%.9g, %.9g) = %.9g [library=%d]\n", (double)point, (double)step, (double)result, functions->implementation);
        return 0;
    }

    if (command == 2) {
        int first, second;
        if (read_integer(&cursor, &first) != 0 || read_integer(&cursor, &second) != 0 || *skip_space(cursor) != '\0' || first <= 0 || second <= 0) {
            fprintf(stderr, "Expected: 2 <positive int A> <positive int B>\n");
            return 0;
        }
        errno = 0;
        int result = functions->gcf(first, second);
        if (errno != 0 || result <= 0) {
            fprintf(stderr, "GCF failed: %s.\n", errno != 0 ? strerror(errno) : "invalid result");
            return 0;
        }
        printf("GCF(%d, %d) = %d [library=%d]\n", first, second, result, functions->implementation);
        return 0;
    }

    fprintf(stderr, "Unknown command %d: expected 0, 1, or 2\n", command);
    return 0;
}

int run_cli(const char *mode, Functions *functions, SwitchFunction switch_library, void *context)
{
    char *line = NULL;
    size_t capacity = 0;
    int status = 0;

    printf("%s; library %d.\n"
           "1 A deltaX : derivative of cos(A), radians\n"
           "2 A B      : greatest common divisor of positive integers\n"
           "0          : switch library (program2 only)\n"
           "EOF / Ctrl+D : exit\n", mode, functions->implementation);

    while(1) {
        if (fflush(stdout) == EOF) {
            perror("write stdout");
            status = -1;
            break;
        }

        errno = 0;
        ssize_t length = getline(&line, &capacity, stdin);
        if (length < 0) {
            if (!feof(stdin)) {
                if (errno != 0)
                    perror("read stdin");
                else
                    fprintf(stderr, "Failed to read stdin\n");
                status = -1;
            }
            break;
        }

        if (process_line(line, functions, switch_library, context) != 0) {
            status = -1;
            break;
        }
    }

    free(line);
    if (fflush(stdout) == EOF || ferror(stdout)) {
        if (status == 0)
            perror("write stdout");
        status = -1;
    }
    return status;
}
