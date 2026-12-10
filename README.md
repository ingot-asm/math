# ingot/math

A **raw** package (PACKAGES.md, "Raw packages"): plain assembly with the
platform calling convention, usable without Ingot.

- `Libm.<arch>.s` + `libm_data.s` — musl 1.2.6's double-precision libm,
  ported bit for bit: the same algorithm, tables and operation order, so
  every CPU gives the same bits as the reference PHP (no FMA).
- `Float.<arch>.s` — float ↔ text exactly as PHP 8.5 (and SQLite) do it:
  correctly rounded decimal parsing, `zend_dtoa`, `%G`-style and `printf`
  conversions, PHP's `round()`, `fmod`, int casts, `is_numeric` scanning.

Its PHP-facing side — `(string)$float` and JSON floats as Ingot strings in
the request arena — is `src/Bridge/Ingot/`, linked only when `ingot/core`
is in the build.

## Calling convention

**Doubles travel as raw IEEE-754 bits in general registers** (not in
`xmm0`/`d0`): a `double` argument is its 64-bit pattern in the next integer
argument register, a `double` result is returned in `rax` / `x0`.

| | x86-64 (System V) | arm64 (AAPCS64) |
|---|---|---|
| arguments | `rdi, rsi, rdx, rcx` | `x0, x1, x2, x3` |
| results | `rax` (, `rdx`, `rcx`) | `x0` (, `x1`, `x2`) |
| preserved | `rbx, rbp, r12–r15` | `x19–x28, x29, x30`, `d8–d15` (never touched) |
| clobbered | the other general registers, every `xmm` | the other general registers, `d0–d7`, `d16–d31` |

The third result register (`rcx` / `x2`) is an extension of the ABI, used by
`_math_num_scan` only.

## Entry points

| Function | Arguments → results |
|---|---|
| `_math_sqrt`, `_math_sin`, `_math_cos`, `_math_tan`, `_math_asin`, `_math_acos`, `_math_atan`, `_math_sinh`, `_math_cosh`, `_math_tanh`, `_math_asinh`, `_math_acosh`, `_math_atanh`, `_math_exp`, `_math_exp2`, `_math_expm1`, `_math_log`, `_math_log2`, `_math_log10`, `_math_log1p`, `_math_cbrt` | `x` → `f(x)` (musl, bit for bit) |
| `_math_pow`, `_math_atan2`, `_math_hypot` | `x, y` → `f(x, y)` |
| `_math_flt_pow` | `x, y` → `pow(x, y)` (musl's, as PHP links it) |
| `_math_flt_pow10` | `n ≥ 0` → the double nearest 10ⁿ |
| `_math_flt_fmod` | `x, y` → C `fmod`, exact (leaf) |
| `_math_flt_round` | `bits, places, mode` → PHP 8.5 `round()`; mode 1 HALF_UP, 2 HALF_DOWN, 3 HALF_EVEN, 4 HALF_ODD |
| `_math_flt_to_int` | `bits` → `(int)` cast: NaN/Inf → 0, out of range → modulo 2⁶⁴ (leaf) |
| `_math_flt_to_int_cap` | `bits` → saturating int, NaN/Inf → 0 (leaf) |
| `_math_flt_strtod` | `ptr, len` → `(bits, consumed)`: `zend_strtod`, correctly rounded; `consumed = 0` when there is no number |
| `_math_num_scan` | `ptr, len, allow_errors` → `(type, value, info)`: PHP's `is_numeric_string_ex`; type `MATH_NUM_NONE` / `MATH_NUM_INT` / `MATH_NUM_FLOAT` (`math/api.inc`); info bit 0 = trailing data allowed, bits 1 / 2 = integer overflow up / down |
| `_math_flt_dtoa` | `bits, mode, ndigits` → `(digits, nd, decpt)`: `zend_dtoa` of \|value\| (finite): mode 0 shortest, 2 significant digits, 3 digits after the point; the digits live in the workspace |
| `_math_flt_gcvt` | `bits, ndigit, expchar, buf` → `len`: `zend_gcvt` into `buf` (`ndigit < 0`: shortest round trip) |
| `_math_flt_conv_fp` | `bits, fmt, precision, buf` → `(len, negative)`: `php_conv_fp`, fmt `'F'`, `'e'` or `'E'` |

## The workspace

`_math_flt_dtoa`, `_math_flt_strtod`, `_math_flt_gcvt` and `_math_flt_conv_fp` use about 14 KiB
of scratch (big integers and digit buffers, `math/tvars.inc`). Its location
is the **host's** choice, made at assembly time through `math/host.inc` (the
first one on the include path wins):

- **standalone** (`include/math/host.inc`): one static block, `_math_ws` —
  single-threaded;
- **inside Ingot** (`src/Bridge/Ingot/include/math/host.inc`, put first on
  the include path by `ingot install`, as a bridge): one copy per thread, in the
  thread context.

A multi-threaded host provides its own `math/host.inc` defining
`TLA reg, off` (reg = this thread's workspace + off, clobbering only reg)
and, on x86-64, `TCMPQ0 off` (compare the workspace quad at off with 0),
plus `FN`, `ENTER`, `LEAVE` and `LA` (see `include/arch/<arch>/math/frame.inc`).

## Building standalone

```sh
as -I include -I include/arch/x86_64 -I <platform>/include src/Float.x86_64.s …
```

`os.inc` (the sections; from `ingot/platform-linux` or `-darwin`) is the
only header from outside the package. `tests/raw.sh` checks exactly this —
the sources assemble with no Ingot header and leave nothing undefined — and
runs `tests/raw/driver.<arch>.s`, a syscall-only program that prints
`sin(1)` and `0.1 + 0.2`.
