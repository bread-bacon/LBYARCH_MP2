#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>
#include "c_sdot.h"

#define RUNS 20
#ifdef _DEBUG
#define MODE "DEBUG"
#else
#define MODE "RELEASE"
#endif

typedef void (*kernel_fn)(int, const real_t *, const real_t *, real_t *);

/* average time (ms) of the kernel call only, over RUNS runs */
static double time_kernel(kernel_fn k, int n, const real_t *A, const real_t *B, real_t *out)
{
    LARGE_INTEGER f, t0, t1;
    double total = 0;
    QueryPerformanceFrequency(&f);
    for (int r = 0; r < RUNS; r++) {
        QueryPerformanceCounter(&t0);
        k(n, A, B, out);
        QueryPerformanceCounter(&t1);
        total += (t1.QuadPart - t0.QuadPart) * 1000.0 / f.QuadPart;
    }
    return total / RUNS;
}

/* fast xorshift32 -> value in [0,1) (rand() is too slow for 2^30 elements) */
static real_t rnd(void)
{
    static unsigned int x = 123456789u;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    return (real_t)(x & 0xFFFFFFu) / 16777216.0f;
}

/* MAIN ****************/
int main(void)
{
    const int exps[] = { 20, 24, 28 };   /* n = 2^20, 2^24, 2^28 (can't reach 2^30) */
    printf("Build mode: %s | %d runs per kernel\n\n", MODE, RUNS);

    for (int s = 0; s < 3; s++) {
        real_t *A = NULL, *B = NULL;
        int e = exps[s];

        /* if 2^e doesn't fit in memory, step the exponent down (down to 2^20) */
        for (; e >= 20; e--) {
            A = malloc(((size_t)1 << e) * sizeof *A);
            B = malloc(((size_t)1 << e) * sizeof *B);
            if (A && B) break;
            free(A); free(B); A = B = NULL;
        }
        if (!A) { printf("Allocation failed for 2^%d, skipped\n\n", exps[s]); continue; }

        int n = 1 << e;
        for (int i = 0; i < n; i++) { A[i] = rnd(); B[i] = rnd(); }

        real_t c_out, asm_out;
        double c_ms   = time_kernel(c_sdot,   n, A, B, &c_out);
        double asm_ms = time_kernel(asm_sdot, n, A, B, &asm_out);

        /* C result is the answer key for the asm result */
        double diff = fabs((double)c_out - (double)asm_out);
        double scale = fabs((double)c_out);
        int ok = diff <= 1e-5 * (scale > 1.0 ? scale : 1.0);

        printf("n = 2^%d = %d\n", e, n);
        printf("  C   sdot = %.6f   avg = %.4f ms\n", c_out, c_ms);
        printf("  ASM sdot = %.6f   avg = %.4f ms\n", asm_out, asm_ms);
        printf("  Correctness check (ASM vs C): %s\n\n", ok ? "PASS" : "FAIL");

        free(A); free(B);
    }
    return 0;
}
