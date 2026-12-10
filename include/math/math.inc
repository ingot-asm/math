// ============================================================================
//  math/math.inc — what every Math source includes. Math is a RAW package
//  (PACKAGES.md, "Raw packages"): it uses no Ingot value, allocator or
//  function, only these headers:
//    os.inc          the platform's sections and OS_DARWIN (ingot/platform)
//    math/api.inc    Math's public constants
//    math/host.inc   the host's configuration: FN / ENTER / LEAVE / LA and
//                    TLA, which locates Math's per-thread workspace
//                    (math/tvars.inc). The first math/host.inc on the include
//                    path wins: inside Ingot, Math's Bridge/Ingot one (the
//                    thread context; tools/modules.sh puts active bridges'
//                    include/ first); otherwise Math's own, standalone one.
// ============================================================================
.include "os.inc"
.include "math/api.inc"
.include "math/host.inc"
