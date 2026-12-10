// ============================================================================
//  math/host.inc — Math's host configuration INSIDE Ingot (found ahead of
//  Math/include/math/host.inc: tools/modules.sh puts an active bridge's
//  include/ first). Ingot's own frame macros (Core's arch.inc) and its
//  thread context: Math's workspace fields (math/tvars.inc) are TVARs merged
//  into the build's tvars.inc, reached with Core's TLA.
// ============================================================================
.include "arch.inc"
.include "core/thread.inc"

.ifdef ARCH_X86_64
// compare this thread's workspace quad at off with 0 (sets the flags): a
// direct fs-relative access, the context being the fs base
.macro TCMPQ0 off
    cmp qword ptr fs:[\off], 0
.endm
.endif
