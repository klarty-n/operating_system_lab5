#include "contracts.h"

#include <errno.h>
#include <math.h>

float Derivative(float A, float deltaX)
{
    if (!isfinite(A) || !isfinite(deltaX) || deltaX == 0.0f) {
        errno = EDOM;
        return NAN;
    }

    double point = A;
    double step = deltaX;
    if (point + step == point || point - step == point) {
        errno = ERANGE;
        return NAN;
    }
    return (float)((cos(point + step) - cos(point - step)) / (2.0 * step));
}

int GCF(int A, int B)
{
    if (A <= 0 || B <= 0) {
        errno = EDOM;
        return 0;
    }

    for (int divisor = A < B ? A : B; divisor > 0; --divisor) {
        if (A % divisor == 0 && B % divisor == 0)
            return divisor;
    }
    return 1;
}
