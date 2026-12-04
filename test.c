#include <stdio.h>
#include <stdlib.h>
#include <time.h>

extern void c_sdot(int n, float* A, float* B, float* sdot);
extern void asm_sdot(int n, float* A, float* B, float* sdot);


int main() {
    int sizes[] = { 1 << 20, 1 << 24, 1 << 30 };
    int runs = 20;

    for (int s = 0; s < 3; s++) {
        int n = sizes[s];
        printf("\nTesting n = %d\n", n);

        float* A = (float*)malloc((size_t)n * sizeof(float));
        float* B = (float*)malloc((size_t)n * sizeof(float));

        // fill arrays with simple values USED FOR TESTING
        /*
        for (int i = 0; i < n; i++) {
            A[i] = 1.0f;
            B[i] = 2.0f;
        }*/

        // populate vectors
        srand(1);
        for (int i = 0; i < n; i++) {
            A[i] = (float)(rand() % 10) / 10.0f;
            B[i] = (float)(rand() % 10) / 10.0f;
        }
        


        float c_out = 0.0f;
        float asm_out = 0.0f;
        clock_t start, end;
        double c_time = 0, asm_time = 0;

        // C kernel timing
        for (int r = 0; r < runs; r++) {
            start = clock();
            c_sdot(n, A, B, &c_out);
            end = clock();
            c_time += (double)(end - start) / CLOCKS_PER_SEC * 1000.0;
        }

        // ASM kernel timing
        for (int r = 0; r < runs; r++) {
            start = clock();
            asm_sdot(n, A, B, &asm_out);
            end = clock();
            asm_time += (double)(end - start) / CLOCKS_PER_SEC * 1000.0;
        }

        printf("C output:   %f\n", c_out);
        printf("ASM output: %f\n", asm_out);

        // checking if outputs match for sanity check
        float diff = c_out - asm_out;
        if (diff > -1.0f && diff < 1.0f) {
            printf("Sanity Check: PASSED\n");
        }
        else {
            printf("Sanity Check: FAILED\n");
        }

        printf("C avg time:   %f ms\n", c_time / runs);
        printf("ASM avg time: %f ms\n", asm_time / runs);

        free(A);
        free(B);
    }

    return 0;
}