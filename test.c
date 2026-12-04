#include <stdio.h>

extern void asm_sdot(int n, float* A, float* B, float* sdot);

int main() {
    int n = 5;
    float A[] = { 1.0f, 2.0f, 3.0f, 4.0f, 5.0f };
    float B[] = { 2.0f, 2.0f, 2.0f, 2.0f, 2.0f };
    float sdot = 0.0f;

    asm_sdot(n, A, B, &sdot);

    printf("sdot = %f\n", sdot);
    return 0;
}