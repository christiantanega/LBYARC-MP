PUBLIC dot_asm

.code
; Windows x64 ABI: RCX = n, RDX = A, R8 = B, R9 = sdot.
dot_asm PROC
    xorpd xmm0, xmm0
    test  rcx, rcx
    jz    store_result

dot_loop:
    movsd xmm1, QWORD PTR [rdx]
    mulsd xmm1, QWORD PTR [r8]
    addsd xmm0, xmm1
    add   rdx, 8
    add   r8, 8
    dec   rcx
    jnz   dot_loop

store_result:
    movsd QWORD PTR [r9], xmm0
    ret
dot_asm ENDP
END
