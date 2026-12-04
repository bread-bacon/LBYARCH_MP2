.code

PUBLIC asm_sdot
asm_sdot PROC
    xorps xmm0, xmm0 ; clear accumlator
    xor rax, rax   ; i = 0

loop_start:
    cmp eax, ecx ; check i < n
    jge loop_end

    movss xmm1, REAL4 PTR [rdx + rax*4] ; load A[i]
    movss xmm2, REAL4 PTR [r8 + rax*4]  ;load B[i]
    mulss xmm1, xmm2 ; A[i] * B[i]
    addss xmm0, xmm1   ; add to sum

    inc rax
    jmp loop_start

loop_end:
    movss REAL4 PTR [r9], xmm0 ; store result into sdot
    ret
asm_sdot ENDP

END