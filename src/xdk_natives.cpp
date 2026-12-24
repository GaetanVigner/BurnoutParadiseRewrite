// The launcher's XDK library functions done by Any360's host code (any360/host/xdk_natives.h), beside the C runtime
// functions and the D3D GPU wait step that any360_bind_xdk_crt finds on its own (CMakeLists.txt). Each binding keeps
// the function's own code as its fallback; --any360_xdk_natives=false runs the functions' own code alone. Each address
// is one Any360's db/xdk.json lists for this title.
#include "any360/host/xdk_natives.h"

// Not bound: strchr 8278F150 and XAudio's XMA submit 825E2290 are matched, but the launcher's code does not run
// once BURNOUTUPDATE.XEX is loaded, so the verify counts 0 calls for them (unproven). They come back with a test
// against this title's own copy or a route that reaches them.
