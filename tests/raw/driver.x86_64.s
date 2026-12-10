# Standalone Math check (Linux x86-64, no Ingot): sin(1) at PHP's precision
# 14, then 0.1 + 0.2 parsed and printed shortest — libm, strtod and dtoa on
# the standalone workspace. Prints one line each with raw syscalls.
.intel_syntax noprefix
.globl _start
.text
_start:
    mov rdi, 0x3ff0000000000000         # 1.0
    call _math_sin
    mov rdi, rax
    mov esi, 14
    mov edx, 69                         # 'E'
    lea rcx, [rip + buf]
    call _math_flt_gcvt
    call put
    lea rdi, [rip + s1]
    mov esi, 3
    call _math_flt_strtod
    mov rbx, rax
    lea rdi, [rip + s2]
    mov esi, 3
    call _math_flt_strtod
    movq xmm0, rbx
    movq xmm1, rax
    addsd xmm0, xmm1
    movq rdi, xmm0
    mov rsi, -1
    mov edx, 101                        # 'e'
    lea rcx, [rip + buf]
    call _math_flt_gcvt
    call put
    mov eax, 60
    xor edi, edi
    syscall
put:                                    # write buf[0, rax) + "\n"
    lea rsi, [rip + buf]
    mov byte ptr [rsi + rax], 10
    lea rdx, [rax + 1]
    mov edi, 1
    mov eax, 1
    syscall
    ret
.data
s1: .ascii "0.1"
s2: .ascii "0.2"
buf: .space 64
