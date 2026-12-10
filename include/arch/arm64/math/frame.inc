// ============================================================================
//  math/frame.inc — AArch64 frame macros for standalone Math (the same code
//  as Ingot's arch.inc, so a Math object is identical either way). AAPCS64:
//  ENTER saves x29/x30 and x19-x28.
// ============================================================================
.macro LA reg, sym
.if OS_DARWIN
    adrp \reg, \sym@PAGE
    add  \reg, \reg, \sym@PAGEOFF
.else
    adrp \reg, \sym
    add  \reg, \reg, :lo12:\sym
.endif
.endm
.macro FN name
    SECTION_TEXT
    .globl \name
    .p2align 2
\name:
.endm
.macro ENTER
    stp x29, x30, [sp, #-96]!
    mov x29, sp
    stp x19, x20, [sp, #16]
    stp x21, x22, [sp, #32]
    stp x23, x24, [sp, #48]
    stp x25, x26, [sp, #64]
    stp x27, x28, [sp, #80]
.endm
.macro LEAVE
    ldp x19, x20, [sp, #16]
    ldp x21, x22, [sp, #32]
    ldp x23, x24, [sp, #48]
    ldp x25, x26, [sp, #64]
    ldp x27, x28, [sp, #80]
    ldp x29, x30, [sp], #96
    ret
.endm
// xN = &_math_ws[off] (the standalone workspace; clobbers only xN)
.macro TLA reg, off
    LA \reg, _math_ws
.if ((\off) >> 12)
    add  \reg, \reg, #((\off) >> 12), lsl #12
.endif
.if ((\off) & 0xfff)
    add  \reg, \reg, #((\off) & 0xfff)
.endif
.endm
