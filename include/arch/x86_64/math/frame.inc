// ============================================================================
//  math/frame.inc — x86-64 frame macros for standalone Math (the same code
//  as Ingot's arch.inc, so a Math object is identical either way). SysV:
//  ENTER saves rbp + rbx, r12-r15 and reserves `locals` aligned bytes.
// ============================================================================
.intel_syntax noprefix

.macro LA reg, sym
    lea \reg, [rip + \sym]
.endm
.macro FN name
    SECTION_TEXT
    .globl \name
    .p2align 4
\name:
.endm
.macro ENTER locals=0
    push rbp
    mov rbp, rsp
    push rbx
    push r12
    push r13
    push r14
    push r15
    sub rsp, 8 + ((\locals + 15) & ~15)
.endm
.macro LEAVE
    lea rsp, [rbp - 40]
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbx
    pop rbp
    ret
.endm
// reg = &_math_ws[off] (the standalone workspace; clobbers only reg)
.macro TLA reg, off
    lea \reg, [rip + _math_ws + (\off)]
.endm
// compare the workspace quad at off with 0 (sets the flags)
.macro TCMPQ0 off
    cmp qword ptr [rip + _math_ws + (\off)], 0
.endm
