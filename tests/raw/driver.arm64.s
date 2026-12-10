// Standalone Math check (Linux arm64, no Ingot): sin(1) at PHP's precision
// 14, then 0.1 + 0.2 parsed and printed shortest — libm, strtod and dtoa on
// the standalone workspace. Prints one line each with raw syscalls.
.globl _start
.text
_start:
    mov x0, #0x3ff0000000000000         // 1.0
    bl _math_sin
    mov x1, #14
    mov x2, #69                         // 'E'
    adrp x3, buf
    add x3, x3, :lo12:buf
    bl _math_flt_gcvt
    bl put
    adrp x0, s1
    add x0, x0, :lo12:s1
    mov x1, #3
    bl _math_flt_strtod
    mov x19, x0
    adrp x0, s2
    add x0, x0, :lo12:s2
    mov x1, #3
    bl _math_flt_strtod
    fmov d0, x19
    fmov d1, x0
    fadd d0, d0, d1
    fmov x0, d0
    mov x1, #-1
    mov x2, #101                        // 'e'
    adrp x3, buf
    add x3, x3, :lo12:buf
    bl _math_flt_gcvt
    bl put
    mov x0, #0
    mov x8, #93
    svc #0
put:                                    // write buf[0, x0) + "\n"
    adrp x1, buf
    add x1, x1, :lo12:buf
    mov w9, #10
    strb w9, [x1, x0]
    add x2, x0, #1
    mov x0, #1
    mov x8, #64
    svc #0
    ret
.data
s1: .ascii "0.1"
s2: .ascii "0.2"
buf: .space 64
