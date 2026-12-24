// BURNOUTUPDATE.XEX's XDK library functions bound on Any360's natives (Any360 0.1.1140, natives in guest DLL modules,
// docs/NATIVE_FUNCTIONS.md "In a guest DLL module"), beside the C runtime functions, D3D textures and GPU wait step the
// CMake helpers find on their own (CMakeLists.txt). Each binding keeps the module's own code as its fallback. Each
// address is one Any360's db/xdk.json lists for this title. BURNOUT_UNPROVEN stays undefined: it guards functions whose
// code differs in this build (SetDepthStencilSurface among them, pending Any360's D1).
#include "any360/host/d3d_cases.h"
#include "any360/host/d3d_draw.h"
#include "any360/host/d3d_selftest.h"
#include "any360/host/module_imports.h"
#include "any360/host/xdk_cases.h"
#include "d3d_layout.h"

#define KIND(name) D3dState<::any360::host::rexglue::xdk::d3d_state::name>
#define FIELD(name) D3dState<::any360::host::rexglue::xdk::d3d_state::Field<::any360::xdk::d3d_fields::name>>
#define GUEST(address) extern "C" void sub_##address(PPCContext& __restrict ctx, uint8_t* base);
GUEST(8868FBC8) GUEST(8868DE48) GUEST(88690360) GUEST(88690510) GUEST(88690390) GUEST(88688FE8) GUEST(88686058)
GUEST(888679D0) GUEST(88867A08)

[[maybe_unused]] static const bool kModuleD3d = [] {
  namespace xdk = ::any360::host::rexglue::xdk;
  xdk::SetD3dLayout(burnoutparadise_d3d::kLayout);
  auto& rt = ::any360::host::rexglue::d3d_draw::g_runtime;
  rt.make_room = &sub_8868FBC8;
  rt.destroy_resource = &sub_8868DE48;
  rt.wait_begin = &sub_88690360, rt.wait_step = &sub_88690510, rt.wait_end = &sub_88690390;
  xdk::d3d_state::g_surface_viewport = &sub_88688FE8;
  xdk::d3d_state::g_scissor_packets = &sub_88686058;
  xdk::d3d_state::g_make_room = &sub_8868FBC8;
  return true;
}();


ANY360_XDK_BIND(888679B8, CrtGetExp)
ANY360_XDK_BIND(88867990, CrtSetExp)
ANY360_XDK_BIND(8885D380, CrtCeilNative)
ANY360_XDK_BIND(8885DA40, CrtFloorNative)
ANY360_XDK_BIND(8885DA80, CrtStrncat)
ANY360_XDK_BIND(8885CF38, CrtStrncpy)
ANY360_XDK_BIND(8885F988, CrtToupper)
ANY360_XDK_BIND(8867B3B0, XapiGetLastError)
ANY360_XDK_BIND(8867B360, XapiSetLastError)

ANY360_XDK_BIND_WITH(88697540, D3dDirtyWords, burnoutparadise_d3d::kLayout.command_cursor)
ANY360_XDK_BIND(88686930, KIND(GetBlendFactor))
// SetIndices also starts the D3D self-test (--any360_d3d_selftest=true): the functions that start it in Any360
// (SetShaderConstants, EndVertices) are not bound in this title. One test of a number when it is off.
extern "C" void __imp__sub_8868D830(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_8868D830(PPCContext& __restrict ctx, uint8_t* base) {
  ::any360::host::rexglue::d3d::SawDevice(ctx, base, ctx.r3.u32);
  ::any360::host::rexglue::xdk::KIND(SetIndices)(ctx, base, &__imp__sub_8868D830);
}
ANY360_XDK_BIND(886863D0, KIND(BlendEnable))
ANY360_XDK_BIND(88686890, KIND(BlendFactor))
ANY360_XDK_BIND(886879C0, FIELD(kPrimitiveResetIndex))
ANY360_XDK_BIND(88686760, KIND(SeparateAlphaBlend))
ANY360_XDK_BIND(886875A0, KIND(ViewportEnable))
ANY360_XDK_BIND(88688F48, KIND(Viewport))
ANY360_XDK_BIND(88688670, KIND(ApplyScissor))
ANY360_XDK_BIND(88688CD0, KIND(ViewportFloats))
ANY360_XDK_BIND(8868DDB8, KIND(ResourceType))
ANY360_XDK_BIND(8868E588, KIND(VertexBufferUnlock))
ANY360_XDK_BIND(88689DD0, KIND(FormatBlock))
ANY360_XDK_BIND(8868FDE0, KIND(Reserve))
ANY360_XDK_BIND(88687C30, FIELD(kHiZControlByte1))
ANY360_XDK_BIND(88689D20, KIND(TextureDimensions))
// AddRef and Release: compared with this title's code by Any360's own test (--any360_xdk_verify does not cover D3D_BIND).
ANY360_D3D_BIND(8868E378, ResourceAddRefOrOriginal)
ANY360_D3D_BIND(8868E3F0, ResourceReleaseOrOriginal)

// The D3D self-test's cases (--any360_d3d_selftest): each against the module's own code on generated inputs. AddRef and
// Release, which the verify does not compare, and every bind whose verify count it shares with another bind (blend,
// render state, viewport, state field), so that each address is proven on its own.
namespace burnout_selftest {
namespace xs = ::any360::host::rexglue::xdk::d3d_state;
namespace cs = ::any360::host::rexglue::d3d::state;
namespace xf = ::any360::xdk::d3d_fields;
}  // namespace burnout_selftest
ANY360_D3D_CASE(resource_addref, "Resource AddRef", __imp__sub_8868E378, state::ResourceRefCountCase<false>);
ANY360_D3D_CASE(resource_release, "Resource Release", __imp__sub_8868E3F0, state::ResourceRefCountCase<true>);
ANY360_D3D_CASE(blend_enable, "D3DDevice_SetRenderState_BlendEnable", __imp__sub_886863D0,
                State<burnout_selftest::xs::BlendEnable, burnout_selftest::cs::Blend>);
ANY360_D3D_CASE(separate_alpha_blend, "D3DDevice_SetRenderState_SeparateAlphaBlendEnable", __imp__sub_88686760,
                State<burnout_selftest::xs::SeparateAlphaBlend, burnout_selftest::cs::Blend>);
ANY360_D3D_CASE(get_blend_factor, "D3DDevice_GetRenderState_BlendFactor", __imp__sub_88686930,
                State<burnout_selftest::xs::GetBlendFactor, burnout_selftest::cs::RenderStateFields>);
ANY360_D3D_CASE(blend_factor, "D3DDevice_SetRenderState_BlendFactor", __imp__sub_88686890,
                State<burnout_selftest::xs::BlendFactor, burnout_selftest::cs::RenderStateFields>);
ANY360_D3D_CASE(set_indices, "D3DDevice_SetIndices", __imp__sub_8868D830,
                State<burnout_selftest::xs::SetIndices, burnout_selftest::cs::RenderStateFields>);
ANY360_D3D_CASE(viewport_enable, "D3DDevice_SetRenderState_ViewportEnable", __imp__sub_886875A0,
                State<burnout_selftest::xs::ViewportEnable, burnout_selftest::cs::ViewportEnable>);
ANY360_D3D_CASE(viewport, "D3DDevice_SetViewport", __imp__sub_88688F48,
                State<burnout_selftest::xs::Viewport, burnout_selftest::cs::Viewports<2>>);
ANY360_D3D_CASE(viewport_floats, "D3D_SetViewportFloats", __imp__sub_88688CD0,
                State<burnout_selftest::xs::ViewportFloats, burnout_selftest::cs::Viewports<1>>);
ANY360_D3D_CASE(apply_scissor, "D3D_ApplyScissor", __imp__sub_88688670,
                State<burnout_selftest::xs::ApplyScissor, burnout_selftest::cs::Viewports<0>>);
ANY360_D3D_CASE(primitive_reset_index, "D3DDevice_SetRenderState_PrimitiveResetIndex", __imp__sub_886879C0,
                State<burnout_selftest::xs::Field<burnout_selftest::xf::kPrimitiveResetIndex>, burnout_selftest::cs::FieldInputs<burnout_selftest::xf::kPrimitiveResetIndex>>);
ANY360_D3D_CASE(hiz_control_byte1, "D3DDevice_SetRenderState_HiZControlByte1", __imp__sub_88687C30,
                State<burnout_selftest::xs::Field<burnout_selftest::xf::kHiZControlByte1>, burnout_selftest::cs::FieldInputs<burnout_selftest::xf::kHiZControlByte1>>);
// The CRT functions left unbound, on their own code (sub_), so they can come back once proven.
ANY360_D3D_CASE(crt_add_exp, "CRT _add_exp", sub_888679D0, xdk_case::CrtAddExpCase);
ANY360_D3D_CASE(crt_sptype, "CRT _sptype", sub_88867A08, xdk_case::CrtDoubleToR3<&::any360::xdk::CrtSptype>);
// Not bound:
// - CRT _add_exp 888679D0, _sptype 88867A08, mbtowc 88870BC0, strrchr 88864CB0, wcslen 88861208: 0 calls in the
//   verify on Any360 0.1.1224 (log 049), unproven. _add_exp and _sptype have self-test cases above, on the module's
//   own code; strrchr, wcslen and mbtowc get theirs from a later Any360.
// - XAudio XMA submit 886B0530: its callers have no references but .pdata (dead code), so 0 calls (unproven).
// - D3D_LinkShaders 886981D8: this build takes r4-r7, Any360's native reads r3-r6.
// - D3D_WindowScissorPackets 88686058: this build tests bit 0x20 of the tiling options byte, the native 0x40.
// - D3D_BlockOnFence 8868F568: it declines every call (its fields are not in this title's layout).
// - D3D_FlushStateGroup 886971A8: ANY360_D3D_BIND handlers are not compared by --any360_xdk_verify, so unproven here.

#if defined(BURNOUT_UNPROVEN)
[[maybe_unused]] static const bool kModuleLock =
    (::any360::host::rexglue::d3d_draw::g_runtime.device_slot = 0x88000804u,
     ::any360::host::rexglue::d3d_draw::g_runtime.block_on_fence = &sub_8868F568, true);
ANY360_XDK_BIND(886893E8, KIND(SetDepthStencilSurface))
ANY360_XDK_BIND(88686F28, KIND(DepthBias))
ANY360_XDK_BIND(88689EF0, KIND(TextureLevelBytes))
ANY360_D3D_BIND(8868E030, ResourceLockOrOriginal)
ANY360_D3D_BIND(8868E538, VertexBufferLockOrOriginal)
ANY360_D3D_BIND(88698488, ConstantListOrOriginal)
#endif
