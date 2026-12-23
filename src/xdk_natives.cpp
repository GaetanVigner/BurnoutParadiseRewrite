// The launcher's XDK library functions done by Any360's host code (any360/host/xdk_natives.h), beside the C runtime
// functions and the D3D GPU wait step that any360_bind_xdk_crt finds on its own (CMakeLists.txt). Each binding keeps
// the function's own code as its fallback; --any360_xdk_natives=false runs the functions' own code alone. Each address
// is one Any360's db/xdk.json lists for this title.
#include "any360/host/xdk_natives.h"

// strchr, which tools/xdk_crt.py does not find by its instructions here.
ANY360_XDK_BIND(8278F150, CrtStrchr)
// XAudio's submit of its XMA contexts (xdk::XAudioXmaSubmit), no stack slots.
ANY360_XDK_BIND_XAUDIO_XMA_SUBMIT(825E2290, kNone)
