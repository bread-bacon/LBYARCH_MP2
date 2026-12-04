.code

PUBLIC asm_sdot
asm_sdot PROC
    xorpd xmm0, xmm0 ; clear accumlator
    xor rax, rax   ; i = 0

loop_start:
    cmp eax, ecx ; check i < n
    jge loop_end

    movsd xmm1, QWORD PTR [rdx + rax*8] ; load A[i]
    movsd xmm2, QWORD PTR [r8 + rax*8]  ;load B[i]
    mulsd xmm1, xmm2 ; A[i] * B[i]
    addsd xmm0, xmm1   ; add to sum

    inc rax
    jmp loop_start

loop_end:
    movsd QWORD PTR [r9], xmm0 ; store result into sdot
    ret
asm_sdot ENDP

END