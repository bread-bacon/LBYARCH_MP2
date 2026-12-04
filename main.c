#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>
#include "c_sdot.h"

#define NUM_RUNS 20

#ifdef _DEBUG
#define BUILD_MODE "DEBUG"
#else
#define BUILD_MODE "RELEASE"
#endif

/* ---------- helpers ---------- */

static unsigned int rng_state = 123456789u;

/* fast xorshift32 -> float in [0,1) (rand() is too slow for 2^30 elements) */
static real_t next_value(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return (real_t)(rng_state & 0xFFFFFF) / (real_t)0x1000000;
}

static void init_vectors(real_t *A, real_t *B, int n)
{
    for (int i = 0; i < n; i++) {
        A[i] = next_value();
        B[i] = next_value();
    }
}

static double now_ms(void)
{
    static LARGE_INTEGER freq = { 0 };
    LARGE_INTEGER t;
    if (freq.QuadPart == 0)
        QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&t);
    return (double)t.QuadPart * 1000.0 / (double)freq.QuadPart;
}

/* runs a kernel NUM_RUNS times, returns the average time in ms*/
typedef void (*kernel_fn)(int, const real_t *, const real_t *, real_t *);

static double time_kernel(kernel_fn kernel, int n,
                          const real_t *A, const real_t *B, real_t *result)
{
    double total = 0.0;

    for (int r = 0; r < NUM_RUNS; r++) {
        *result = 0;
        double start = now_ms();
        kernel(n, A, B, result);
        double end = now_ms();
        total += end - start;
    }
    return total / NUM_RUNS;
}

/* ---------- main ---------- */

int main(void)
{
    /*sizes: 2^20, 2^24, 2^30 (falls back to 2^29 / 2^28 if memory is short) */
    const int exponents[] = { 20, 24, 30 };
    const int num_sizes = (int)(sizeof(exponents) / sizeof(exponents[0]));

    printf("=== Dot Product: C vs x86-64 ASM (scalar SIMD) ===\n");
    printf("Build mode : %s\n", BUILD_MODE);
    printf("Element    : %s (%zu bytes)\n", sizeof(real_t) == 4 ? "float" : "double", sizeof(real_t));
    printf("Runs/kernel: %d\n\n", NUM_RUNS);

    for (int s = 0; s < num_sizes; s++) {
        int exp = exponents[s];
        real_t *A = NULL, *B = NULL;

        /* try the requested size, then reduce the exponent until it fits in memory */
        for (; exp >= 20; exp--) {
            size_t bytes = ((size_t)1 << exp) * sizeof(real_t);
            A = (real_t *)malloc(bytes);
            B = (real_t *)malloc(bytes);
            if (A && B)
                break;
            free(A);
            free(B);
            A = B = NULL;
            printf("[!] Could not allocate 2^%d elements per vector, trying 2^%d...\n", exp, exp - 1);
        }
        if (!A || !B) {
            printf("[!] Allocation failed for requested n = 2^%d, skipping.\n\n", exponents[s]);
            continue;
        }

        int n = 1 << exp;
        init_vectors(A, B, n);

        real_t c_result = 0, asm_result = 0;
        double c_avg   = time_kernel(c_sdot,   n, A, B, &c_result);
        double asm_avg = time_kernel(asm_sdot, n, A, B, &asm_result);

        /* correctness: C output is the answer key for the asm output */
        double diff = fabs((double)c_result - (double)asm_result);
        double rel  = (c_result != 0) ? diff / fabs((double)c_result) : diff;
        int correct = (rel <= 1e-6);

        printf("n = 2^%d = %d\n", exp, n);
        printf("  C   sdot = %.6f   avg time = %.4f ms\n", (double)c_result,   c_avg);
        printf("  ASM sdot = %.6f   avg time = %.4f ms\n", (double)asm_result, asm_avg);
        printf("  Correctness check (ASM vs C): %s (abs diff = %.9g)\n",
               correct ? "PASS - x86-64 output matches C" : "FAIL - outputs differ", diff);
        printf("  Speed: C/ASM time ratio = %.3fx\n\n", asm_avg > 0 ? c_avg / asm_avg : 0.0);

        free(A);
        free(B);
    }

    return 0;
}
