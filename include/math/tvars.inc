// ============================================================================
//  math/tvars.inc — Math's per-thread workspace: the big integers and digit
//  buffers of _math_flt_dtoa / _math_flt_strtod / _math_flt_gcvt / _math_flt_conv_fp (Float.<arch>.s),
//  about 14 KiB. TVAR name, size[, align]: Math's sources reach a field with
//  TLA reg, T<name>. Inside Ingot the fields join the thread context (the
//  build merges this file, [build] tvars); standalone they are offsets into
//  one static block, _math_ws (math/host.inc: one thread only).
//  Line-start // comments and trailing /* */ comments only.
// ============================================================================
TVAR _fl_out, 64, 16
TVAR _fl_b0, 1608, 16
TVAR _fl_b1, 1608, 16
TVAR _fl_b2, 1608, 16
TVAR _fl_b3, 1608, 16
TVAR _fl_b4, 1608, 16
TVAR _fl_dH, 880, 16
TVAR _fl_dV, 880, 16
TVAR _fl_dL, 880, 16
TVAR _fl_dT, 880, 16
TVAR _fl_dig, 880, 16
TVAR _fl_sdig, 816, 16
TVAR _fl_pad, 720, 16
