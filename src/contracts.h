#ifndef LAB5_CONTRACTS_H
#define LAB5_CONTRACTS_H

float Derivative(float A, float deltaX);
int GCF(int A, int B);

typedef float (*DerivativeFunction)(float, float);
typedef int (*GCFFunction)(int, int);

typedef struct {
    DerivativeFunction derivative;
    GCFFunction gcf;
    int implementation;
} Functions;

#endif
