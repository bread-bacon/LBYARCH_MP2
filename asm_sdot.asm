%include "io64.inc"

section .data
    n dd 5
    vecA dd 1.0, 2.0, 3.0, 4.0, 5.0
    vecB dd 2.0, 2.0, 2.0, 2.0, 2.0
    sdot dd 0.0

section .text
global main

main:
    mov rbp, rsp ; for debugging

    mov ecx, [n] ; n
    lea rdx, [vecA]     ; vec A
    lea r8, [vecB] ; vec B
    lea r9, [sdot]
    call asm_sdot

    xor rax, rax
    ret

asm_sdot:
    xorps xmm0, xmm0 ; clear accumlator
    xor rax, rax   ; i = 0

loop_start:
    cmp eax, ecx ; check i < n
    jge loop_end

    movss xmm1, dword [rdx + rax*4] ; load A[i]
    movss xmm2, dword [r8 + rax*4]  ;load B[i]
    mulss xmm1, xmm2 ; A[i] * B[i]
    addss xmm0, xmm1   ; add to sum

    inc rax
    jmp loop_start
    
loop_end:
    %include "io64.inc"

section .data
    n dd 5
    vecA dd 1.0, 2.0, 3.0, 4.0, 5.0
    vecB dd 2.0, 2.0, 2.0, 2.0, 2.0
    sdot dd 0.0

section .text
global main

main:
    mov rbp, rsp ; for debugging

    mov ecx, [n] ; n
    lea rdx, [vecA]     ; vec A
    lea r8, [vecB] ; vec B
    lea r9, [sdot]
    call asm_sdot

    xor rax, rax
    ret

asm_sdot:
    xorps xmm0, xmm0 ; clear accumlator
    xor rax, rax   ; i = 0

loop_start:
    cmp eax, ecx ; check i < n
    jge loop_end

    movss xmm1, dword [rdx + rax*4] ; load A[i]
    movss xmm2, dword [r8 + rax*4]  ;load B[i]
    mulss xmm1, xmm2 ; A[i] * B[i]
    addss xmm0, xmm1   ; add to sum

    inc rax
    jmp loop_start
    
loop_end:
    movss dword [r9], xmm0 ; store result into sdot
    PRINT_HEX 4, [sdot]

    ret
