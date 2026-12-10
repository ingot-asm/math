// ============================================================================
//  math/host.inc — STANDALONE host configuration (no Ingot): Math's own
//  frame macros (math/frame.inc, per architecture) and its workspace as one
//  static block, _math_ws, so standalone Math is single-threaded: a
//  multi-threaded host supplies its own math/host.inc ahead of this one on
//  the include path (as Bridge/Ingot/include/math/host.inc does), defining
//  TLA reg, off  =  reg = &this thread's workspace + off  (clobbers only reg)
//  and, on x86-64, TCMPQ0 off  =  cmp qword [workspace + off], 0.
// ============================================================================
.include "math/frame.inc"

.set MATH_WS_SIZE, 0
.macro TVAR name, size, align=8
    .set MATH_WS_SIZE, (MATH_WS_SIZE + (\align) - 1) & ~((\align) - 1)
    .equ T\name, MATH_WS_SIZE
    .set MATH_WS_SIZE, MATH_WS_SIZE + (\size)
.endm
.include "math/tvars.inc"
.if OS_DARWIN
    .comm _math_ws, MATH_WS_SIZE, 4     /* Mach-O: log2 alignment */
.else
    .comm _math_ws, MATH_WS_SIZE, 16
.endif
