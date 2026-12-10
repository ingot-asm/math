// ============================================================================
//  math/api.inc — ingot/math's public constants (README.md: the raw API).
//  Pure constants: usable from any assembly file, either architecture.
// ============================================================================

// _math_num_scan's type codes. They equal Ingot's V_INT / V_FLOAT tags, so the
// framework uses them unchanged (Bridge/Ingot checks this at assembly time).
.equ MATH_NUM_NONE,  0      /* not numeric */
.equ MATH_NUM_INT,   2      /* the value is an int64 */
.equ MATH_NUM_FLOAT, 9      /* the value is IEEE-754 binary64 bits */
