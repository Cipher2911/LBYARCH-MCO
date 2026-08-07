.code

; void saxpy_asm(int n, float A, float* X, float* Y, float* Z)
saxpy_asm proc
    mov r10, [rsp + 40] 
    
    xor rax, rax        

loop_start:
    cmp rax, rcx        
    jge loop_end        

    movss xmm0, dword ptr [r8 + rax*4] 
    
    ; Multiply XMM0 by A (which is in XMM1) -> XMM0 = A * X[i]
    mulss xmm0, xmm1                   
    
    ; Add Y[i] to XMM0 -> XMM0 = A * X[i] + Y[i]
    addss xmm0, dword ptr [r9 + rax*4] 
    
    ; Store the result into Z[i]
    movss dword ptr [r10 + rax*4], xmm0 

    ; Increment counter (i++)
    inc rax             
    jmp loop_start      

loop_end:
    ret
saxpy_asm endp

end