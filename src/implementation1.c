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
    if (point + step == point) {
        errno = ERANGE;
        return NAN;
    }
    return (float)((cos(point + step) - cos(point)) / step);
}

int GCF(int A, int B)
{
    if (A <= 0 || B <= 0) {
        errno = EDOM;
        return 0;
    }

    while (B != 0) {
        int remainder = A % B;
        A = B;
        B = remainder;
    }
    return A;
}
