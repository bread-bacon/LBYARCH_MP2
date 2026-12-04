#ifndef C_SDOT_H
#define C_SDOT_H

/*change to double if assembly kernel is converted to double precision*/
typedef float real_t;

/* C kernel: *sdot = sum_{i=0}^{n-1} A[i] * B[i] */
void c_sdot(int n, const real_t *A, const real_t *B, real_t *sdot);

/* x86-64 assembly kernel (asm_sdot.asm, MASM).
 * Win64 ABI: n -> ECX, A -> RDX, B -> R8, &sdot -> R9 */
extern void asm_sdot(int n, const real_t *A, const real_t *B, real_t *sdot);

#endif
