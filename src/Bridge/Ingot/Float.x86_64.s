# ============================================================================
#  Math's Ingot bridge — PHP's float-to-string casts as Ingot strings: the
#  raw _math_flt_gcvt (Math/src/Float.x86_64.s) into the thread's Math workspace,
#  then copied into the request arena (Core). Linked when ingot/core is in
#  the build (always, in the framework).
# ============================================================================
.include "ingot.inc"
.include "math/api.inc"

# The raw numeric-string scanner's type codes are Ingot's value tags, so
# Core uses them unchanged.
.if MATH_NUM_INT != V_INT
    .error "math/api.inc MATH_NUM_INT must equal V_INT"
.endif
.if MATH_NUM_FLOAT != V_FLOAT
    .error "math/api.inc MATH_NUM_FLOAT must equal V_FLOAT"
.endif

# (ptr, len) _math_flt_to_str(bits) — (string)$float: precision = 14 ("%.14G")
FN _math_flt_to_str
    sub rsp, 8
    mov esi, 14
    mov edx, 69                     # 'E'
    TLA rcx, T_fl_out
    call _math_flt_gcvt
    mov rsi, rax
    TLA rdi, T_fl_out
    call _core_arena_dup
    add rsp, 8
    ret

# (ptr, len) _math_flt_json(bits) — json_encode / var_export: serialize_precision
# = -1 (shortest round trip, 'e'); the value must be finite
FN _math_flt_json
    sub rsp, 8
    mov rsi, -1
    mov edx, 101                    # 'e'
    TLA rcx, T_fl_out
    call _math_flt_gcvt
    mov rsi, rax
    TLA rdi, T_fl_out
    call _core_arena_dup
    add rsp, 8
    ret
