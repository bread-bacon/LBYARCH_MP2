#include "c_sdot.h"

void c_sdot(int n, const real_t *A, const real_t *B, real_t *sdot)
{
    real_t sum = 0;

    for (int i = 0; i < n; i++)
        sum += A[i] * B[i];

    *sdot = sum;
}
