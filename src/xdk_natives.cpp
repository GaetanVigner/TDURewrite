// The C runtime's copies and fills and the XDK's vector copy as host routines (Any360's native replacements of
// library functions, any360/host/xdk_natives.h) instead of recompiled loops of byte-swapped loads and stores. Each
// keeps the function's own code for the calls it does not take (memory that is not plain, overlaps its code treats
// its own way). --any360_xdk_natives=false runs the functions' own code; --any360_xdk_verify=true runs
// both on every call and compares them (how these bindings were checked).
#include <rex/cvar.h>

#include "any360/host/xdk_natives.h"

// memcpy: the long copy with prefetch; saves its destination at r1 - 8.
ANY360_XDK_BIND(82645BF0, CrtMemcpy)
// The plain forward copy: bytes to alignment, then words.
ANY360_XDK_BIND(82646010, CrtCopyForward)
// memset.
ANY360_XDK_BIND(826460C0, CrtMemset)
// memmove: memcpy below the source, a backward copy above it.
ANY360_XDK_BIND(82644930, CrtMemmove)
// The XDK's vector copy (16-byte vectors, cache lines zeroed ahead); 0x82BA94A0 is the global its byte loop
// subtracts from the count (1).
ANY360_XDK_BIND_WITH(82696950, XMemCpy, 0x82BA94A0)
// The C runtime's string functions. wcsncpy (sub_82644158) has the same replacement in Any360 and is not bound: no
// run of the game has called it with both sides compared.
ANY360_XDK_BIND(826431B0, CrtWcslen)
ANY360_XDK_BIND(82641450, CrtStrchr)
ANY360_XDK_BIND(82640DE0, CrtStrrchr)
ANY360_XDK_BIND(8263FF40, CrtStrncmp)
ANY360_XDK_BIND(826401C8, CrtStrncpy)
ANY360_XDK_BIND(82640228, CrtStrncat)
ANY360_XDK_BIND(82640DC0, CrtWcscpy)
ANY360_XDK_BIND(82640938, CrtTolower)
ANY360_XDK_BIND(82644140, CrtToupper)
ANY360_XDK_BIND(827834F0, CrtStricmp)
ANY360_XDK_BIND(82644078, CrtStrstr)
// Havok's strlen and strcmp, built as loops of bytes.
ANY360_XDK_BIND(82545950, CrtStrlen)
ANY360_XDK_BIND(82545700, CrtStrcmp)
// The C runtime's helpers on a double's bits: _get_exp and _set_exp (each is in the image twice), _isnan and _sptype.
// _finite (sub_82654358) and _add_exp (sub_8264C938) have their replacements in Any360 too and are not bound: the game's
// runs do not call them, and the self-test below finds them right (3,000 calls each, none different) but slower than
// the functions' own code (2.5 -> 3.8 ns and 7.5 -> 8.8 ns).
ANY360_XDK_BIND(8264C920, CrtGetExp)
ANY360_XDK_BIND(82646788, CrtGetExp)
ANY360_XDK_BIND(826467A0, CrtSetExp)
ANY360_XDK_BIND(8264C8F8, CrtSetExp)
ANY360_XDK_BIND(82654378, CrtIsnan)
ANY360_XDK_BIND(8264C998, CrtSptype)
// wcscmp and wcsncpy. mbtowc (sub_8265D078) has its replacement in Any360 too and is not bound: checked in game
// (39 calls, none different), it is slower than the function's own code (--any360_xdk_bench: 14.1 -> 17.5 ns, 0.8x).
ANY360_XDK_BIND(82783FC8, CrtWcscmp)
ANY360_XDK_BIND(82644158, CrtWcsncpy)
// asin and atan2 with this build's coefficient tables
static constexpr ::any360::xdk::CrtAsinBuild kAsin{0x82BA6770};
static constexpr ::any360::xdk::CrtAtan2Build kAtan2{0x82BA67F8};
ANY360_XDK_BIND_WITH(82641378, CrtAsin, kAsin)  // asin
ANY360_XDK_BIND_WITH(82641D30, CrtAtan2, kAtan2)  // atan2
// XAPI's GetLastError and SetLastError, two copies each.
ANY360_XDK_BIND(82697068, XapiGetLastError)
ANY360_XDK_BIND(82694A68, XapiGetLastError)
ANY360_XDK_BIND(82697018, XapiSetLastError)
ANY360_XDK_BIND(82697088, XapiSetLastError)
// The D3D runtime's GPU wait step (8 db16cyc pauses, then the device's stop flag, the read pointer and the hang
// check): its eight callers loop on it while the GPU has not passed a ring position or written a fence. It sleeps
// until the GPU moves on instead of spinning (any360_d3d_wait_sleep).
ANY360_XDK_BIND(826737B8, D3dGpuWaitStep)
// The D3D runtime's upload of the shader constants a mask marks as changed into the command buffer; this runtime
// keeps the buffer's write pointer at device + 40.
ANY360_XDK_BIND_WITH(8268DEF0, D3dDirtyConstants, 40)
// The same upload for the constants of 4 bytes a bit.
ANY360_XDK_BIND_WITH(8268DB50, D3dDirtyWords, 40)
// The D3D runtime's copy of the title's shader constants into the device.
ANY360_XDK_BIND(8266B808, D3dSetShaderConstants)
// XAudio's mix with a volume ramp.
ANY360_XDK_BIND(826B50B8, XAudioMixRamp)
// XAudio's fill of a block's buffer with its value, one build a size (floats).
ANY360_XDK_BIND_WITH(826B9EA0, XAudioFill, 128)
ANY360_XDK_BIND_WITH(826B9F70, XAudioFill, 256)
ANY360_XDK_BIND_WITH(826B9E38, XAudioFill, 512)
ANY360_XDK_BIND_WITH(826B9FD8, XAudioFill, 1024)
ANY360_XDK_BIND_WITH(826B9F08, XAudioFill, 2048)
ANY360_XDK_BIND_WITH(826BA040, XAudioFill, 4096)
ANY360_XDK_BIND_WITH(826B9DD0, XAudioFill, 16384)
// XAudio's mix (its lock 0x82C20700, XMemSet's step global 0x82BA94A4) and its I3DL2 reverb (build D), vmaddfp fused:
// the lines of Any360's tools/xaudio_bindings.py.
ANY360_XDK_BIND_XAUDIO_MIX(826B5240, 0x82C20700, 0x82BA94A4, kFused)
ANY360_XDK_BIND_XAUDIO_I3DL2(826B2260, kD, kFused)
// XAudio's I3DL2 process (the mix's lock, the reverb 826B2260) and its XMA submit (its stack slots kept).
ANY360_XDK_BIND_XAUDIO_I3DL2_PROCESS(826B39C0, 0x82C20700, 826B2260)
ANY360_XDK_BIND_XAUDIO_XMA_SUBMIT(826A88F8, kSpills)

// The self-test's cases of the replacements the game's runs do not call (any360_d3d_selftest): its recompiled code and
// the replacement on generated inputs.
#include "any360/host/xdk_cases.h"
// _finite and _add_exp are not bound: their recompiled functions are the originals.
extern "C" void sub_82654358(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_8264C938(PPCContext& __restrict ctx, uint8_t* base);
namespace {
using namespace any360::host::rexglue::d3d;
ANY360_D3D_CASE(crt_finite, "_finite", sub_82654358, CrtDoubleToR3<&any360::xdk::CrtFinite>);
ANY360_D3D_CASE(crt_isnan, "_isnan", __imp__sub_82654378, CrtDoubleToR3<&any360::xdk::CrtIsnan>);
ANY360_D3D_CASE(crt_sptype, "_sptype", __imp__sub_8264C998, CrtDoubleToR3<&any360::xdk::CrtSptype>);
ANY360_D3D_CASE(crt_add_exp, "_add_exp", sub_8264C938, CrtAddExpCase);
ANY360_D3D_CASE(crt_wcscmp, "wcscmp", __imp__sub_82783FC8, CrtWcscmpCase);
ANY360_D3D_CASE(xaudio_fill_256, "XAudio fill 256", __imp__sub_826B9F70, XAudioFillCase<256>);
ANY360_D3D_CASE(xaudio_fill_512, "XAudio fill 512", __imp__sub_826B9E38, XAudioFillCase<512>);
ANY360_D3D_CASE(xaudio_fill_1024, "XAudio fill 1024", __imp__sub_826B9FD8, XAudioFillCase<1024>);
ANY360_D3D_CASE(xaudio_fill_2048, "XAudio fill 2048", __imp__sub_826B9F08, XAudioFillCase<2048>);
ANY360_D3D_CASE(xaudio_fill_4096, "XAudio fill 4096", __imp__sub_826BA040, XAudioFillCase<4096>);
}  // namespace

// The D3D runtime's state functions: their native replacements read and write the device at this title's offsets
// (d3d_layout.h, which the build makes from Any360's titles/tdu/d3d_layout.json: any360_d3d_layout in CMakeLists.txt),
// set before the title's first D3D call.
// Names and addresses: Any360's titles/tdu/d3d_names.json.
// The render-state getters and setters slower than the title's own code in the self-test (one-load getters 0.80x,
// some setters 0.83-0.86x) are not bound; their cases stay registered.
#include "any360/host/d3d_cases.h"
#include "d3d_layout.h"
[[maybe_unused]] static const bool kD3dLayoutSet =
    (::any360::host::rexglue::xdk::SetD3dLayout(tdu_d3d::kLayout), true);
// DrawVerticesUP's native calls the title's BeginVertices (sub_82676778) and copies the vertices with memcpy
// (sub_82645BF0).
extern "C" void sub_82676778(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82645BF0(PPCContext& __restrict ctx, uint8_t* base);
[[maybe_unused]] static const bool kDrawUpFunctionsSet =
    (::any360::host::rexglue::xdk::d3d_state::g_begin_vertices = &sub_82676778,
     ::any360::host::rexglue::xdk::d3d_state::g_vertex_copy = &sub_82645BF0, true);
// tdu_d3d_natives off: each function below runs its own code.
REXCVAR_DEFINE_BOOL(tdu_d3d_natives, true, "Kernel",
                    "Any360: the D3D runtime's state functions done by Any360's natives (on this title's layout)");
// Written by hand around the handler (for the tdu_d3d_natives switch), so ANY360_XDK_BOUND registers each binding for
// the verify's report by address and its coverage.
#define TDU_BIND_D3D(address, handler)                                                \
  extern "C" void __imp__sub_##address(PPCContext& __restrict ctx, uint8_t* base);    \
  extern "C" void sub_##address(PPCContext& __restrict ctx, uint8_t* base) {          \
    if (!REXCVAR_GET(tdu_d3d_natives)) return __imp__sub_##address(ctx, base);        \
    ::any360::host::rexglue::xdk::handler(ctx, base, &__imp__sub_##address);          \
  }                                                                                   \
  ANY360_XDK_BOUND(address, handler)
TDU_BIND_D3D(82665740, D3dState<::any360::host::rexglue::xdk::d3d_state::CullMode>)  // D3DDevice_SetRenderState_CullMode
TDU_BIND_D3D(82665770, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kFillMode>>)  // D3DDevice_SetRenderState_FillMode
TDU_BIND_D3D(82665BE8, D3dState<::any360::host::rexglue::xdk::d3d_state::SeparateAlphaBlend>)  // D3DDevice_SetRenderState_SeparateAlphaBlendEnable
TDU_BIND_D3D(82665CE8, D3dState<::any360::host::rexglue::xdk::d3d_state::AlphaFunc>)  // D3DDevice_SetRenderState_AlphaFunc
TDU_BIND_D3D(82665DB0, D3dState<::any360::host::rexglue::xdk::d3d_state::GetBlendFactor>)  // D3DDevice_GetRenderState_BlendFactor
TDU_BIND_D3D(82665E78, D3dState<::any360::host::rexglue::xdk::d3d_state::ZWriteEnable>)  // D3DDevice_SetRenderState_ZWriteEnable
TDU_BIND_D3D(82665F70, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kStencilFunc>>)  // D3DDevice_SetRenderState_StencilFunc
TDU_BIND_D3D(82666020, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kStencilPass>>)  // D3DDevice_SetRenderState_StencilPass
TDU_BIND_D3D(82666050, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kCcwStencilFunc>>)  // D3DDevice_SetRenderState_CCW_StencilFunc
TDU_BIND_D3D(82666100, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kCcwStencilPass>>)  // D3DDevice_SetRenderState_CCW_StencilPass
TDU_BIND_D3D(82666248, D3dState<::any360::host::rexglue::xdk::d3d_state::SlopeScaleDepthBias>)  // D3DDevice_SetRenderState_SlopeScaleDepthBias
TDU_BIND_D3D(82666310, D3dState<::any360::host::rexglue::xdk::d3d_state::DepthBias>)  // D3DDevice_SetRenderState_DepthBias
TDU_BIND_D3D(826663B8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kMultiSampleAntiAlias>>)  // D3DDevice_SetRenderState_MultiSampleAntiAlias
TDU_BIND_D3D(82666A50, D3dState<::any360::host::rexglue::xdk::d3d_state::ViewportEnable>)  // D3DDevice_SetRenderState_ViewportEnable
TDU_BIND_D3D(82666F40, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kPrimitiveResetEnable>>)  // D3DDevice_SetRenderState_PrimitiveResetEnable
TDU_BIND_D3D(82666F90, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kAlphaToMaskEnable>>)  // D3DDevice_SetRenderState_AlphaToMaskEnable
TDU_BIND_D3D(82666FC0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kAlphaToMaskOffsets>>)  // D3DDevice_SetRenderState_AlphaToMaskOffsets
TDU_BIND_D3D(826670B0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kHiZControlBit3>>)  // D3D_SetHiZControlBit3
TDU_BIND_D3D(826670E0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kHiZControlBit2>>)  // D3D_SetHiZControlBit2
TDU_BIND_D3D(82667140, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kHiZControlByte1>>)  // D3D_SetHiZControlByte1
TDU_BIND_D3D(82667110, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kHiZControlBit5>>)  // D3D_SetHiZControlBit5
TDU_BIND_D3D(82667130, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kGetHiZControlBit5>>)  // D3D_GetHiZControlBit5
TDU_BIND_D3D(826678F8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kGetAddressU>>)  // D3DDevice_GetSamplerState_AddressU
TDU_BIND_D3D(82667948, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kGetAddressV>>)  // D3DDevice_GetSamplerState_AddressV
TDU_BIND_D3D(82668050, D3dState<::any360::host::rexglue::xdk::d3d_state::SetVertexDeclaration>)  // D3DDevice_SetVertexDeclaration
TDU_BIND_D3D(82670A80, D3dState<::any360::host::rexglue::xdk::d3d_state::TextureDimensions>)  // D3D_TextureDimensions
TDU_BIND_D3D(82670E48, D3dState<::any360::host::rexglue::xdk::d3d_state::FormatBlock>)  // D3D_GpuFormatBlock
TDU_BIND_D3D(826786D0, D3dState<::any360::host::rexglue::xdk::d3d_state::ResourceType>)  // D3DResource_GetType
TDU_BIND_D3D(8268F160, D3dState<::any360::host::rexglue::xdk::d3d_state::FlushCpuRange>)  // D3D_FlushCpuCacheRange
TDU_BIND_D3D(82668368, D3dState<::any360::host::rexglue::xdk::d3d_state::SetClipPlane>)  // D3DDevice_SetClipPlane
TDU_BIND_D3D(8266C1F0, D3dState<::any360::host::rexglue::xdk::d3d_state::SetIndices>)  // D3DDevice_SetIndices
TDU_BIND_D3D(82666F70, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kPrimitiveResetIndex>>)  // D3DDevice_SetRenderState_PrimitiveResetIndex
TDU_BIND_D3D(82667EA0, D3dState<::any360::host::rexglue::xdk::d3d_state::SetStreamSource>)  // D3DDevice_SetStreamSource
TDU_BIND_D3D(82673358, D3dState<::any360::host::rexglue::xdk::d3d_state::SetTexture>)  // D3DDevice_SetTexture
TDU_BIND_D3D(82676C48, D3dState<::any360::host::rexglue::xdk::d3d_state::DrawVerticesUp>)  // D3DDevice_DrawVerticesUP
TDU_BIND_D3D(82665858, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendEnable>)  // D3DDevice_SetRenderState_AlphaBlendEnable
TDU_BIND_D3D(82665978, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kColorSource>>)  // D3DDevice_SetRenderState_SrcBlend
TDU_BIND_D3D(826658E8, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kColorOperation>>)  // D3DDevice_SetRenderState_BlendOp
TDU_BIND_D3D(82665A08, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kColorDestination>>)  // D3DDevice_SetRenderState_DestBlend
TDU_BIND_D3D(82665B08, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kAlphaSource>>)  // D3DDevice_SetRenderState_SrcBlendAlpha
TDU_BIND_D3D(82665A98, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kAlphaOperation>>)  // D3DDevice_SetRenderState_BlendOpAlpha
TDU_BIND_D3D(82665B78, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendField<::any360::xdk::D3dBlendField::kAlphaDestination>>)  // D3DDevice_SetRenderState_DestBlendAlpha
TDU_BIND_D3D(82665D18, D3dState<::any360::host::rexglue::xdk::d3d_state::BlendFactor>)  // D3DDevice_SetRenderState_BlendFactor
TDU_BIND_D3D(82667850, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kBorderColor>>)  // D3DDevice_SetSamplerState_BorderColor
TDU_BIND_D3D(8266B6D0, D3dState<::any360::host::rexglue::xdk::d3d_state::GpuBeginShaderConstantF4>)  // D3DDevice_GpuBeginShaderConstantF4
TDU_BIND_D3D(826809C8, D3dState<::any360::host::rexglue::xdk::d3d_state::Reserve>)  // D3D_RingAlloc
TDU_BIND_D3D(826710D0, D3dState<::any360::host::rexglue::xdk::d3d_state::TextureLevelBytes32>)  // D3D_TextureLevelBytes
TDU_BIND_D3D(82679470, D3dState<::any360::host::rexglue::xdk::d3d_state::VertexBufferUnlock>)  // D3DVertexBuffer_Unlock
TDU_BIND_D3D(82667190, D3dState<::any360::host::rexglue::xdk::d3d_state::SamplerFilter<false>>)  // D3DDevice_SetSamplerState_MinFilter
TDU_BIND_D3D(82667280, D3dState<::any360::host::rexglue::xdk::d3d_state::SamplerLodFlag<1>>)  // D3DDevice_SetSamplerState (LOD flag 1)
TDU_BIND_D3D(82667318, D3dState<::any360::host::rexglue::xdk::d3d_state::SamplerFilter<true>>)  // D3DDevice_SetSamplerState_MagFilter
TDU_BIND_D3D(82667408, D3dState<::any360::host::rexglue::xdk::d3d_state::SamplerLodFlag<0>>)  // D3DDevice_SetSamplerState (LOD flag 0)
TDU_BIND_D3D(826674A0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kMipFilter>>)  // D3DDevice_SetSamplerState_MipFilter
TDU_BIND_D3D(82667590, D3dState<::any360::host::rexglue::xdk::d3d_state::SamplerAnisotropy>)  // D3DDevice_SetSamplerState_MaxAnisotropy
TDU_BIND_D3D(826678C0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kAddressU>>)  // D3DDevice_SetSamplerState_AddressU
TDU_BIND_D3D(82667910, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kAddressV>>)  // D3DDevice_SetSamplerState_AddressV
TDU_BIND_D3D(82667960, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kAddressW>>)  // D3DDevice_SetSamplerState_AddressW
TDU_BIND_D3D(826679B0, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kTrilinearThreshold>>)  // D3DDevice_SetSamplerState_TrilinearThreshold
TDU_BIND_D3D(82667A08, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kHGradientExpAdjust>>)  // D3DDevice_SetSamplerState_HGradientExpAdjust
TDU_BIND_D3D(82667A60, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kVGradientExpAdjust>>)  // D3DDevice_SetSamplerState_VGradientExpAdjust
TDU_BIND_D3D(82667AB8, D3dState<::any360::host::rexglue::xdk::d3d_state::Field<any360::xdk::d3d_fields::kForceBorderWToMax>>)  // D3D_SetSamplerForceBorderWToMax
// Their self-test cases (any360_d3d_selftest).
// The ones not bound (slower than their own code) run their recompiled functions as the original.
extern "C" void sub_82665760(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82665790(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_826657D0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82665D08(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82665E98(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82665ED8(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82665F60(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82665F90(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82665FD0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82666010(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82666040(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82666070(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_826660B0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_826660F0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82666120(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_826663D8(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82666990(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_826669A0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_826669B0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_826669D0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_826669F0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82666F60(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82666F88(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82666FB0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_826670D0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82667100(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_826674E0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_826678A0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82667998(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_8268E7C0(PPCContext& __restrict ctx, uint8_t* base);
namespace {
namespace xs = any360::host::rexglue::xdk::d3d_state;
namespace cs = any360::host::rexglue::d3d::state;
using namespace any360::host::rexglue::d3d;
ANY360_D3D_CASE(cull_mode, "SetRenderState_CullMode", __imp__sub_82665740, State<xs::CullMode, cs::RenderStateFields>);
ANY360_D3D_CASE(get_cull, "GetRenderState_CullMode", sub_82665760, State<xs::GetRenderState<any360::xdk::D3dRenderStateRead::kCullMode>, cs::RenderStateFields>);
ANY360_D3D_CASE(field_826AF8E8, "Field_SetRenderState_FillMode", __imp__sub_82665770, State<xs::Field<any360::xdk::d3d_fields::kFillMode>, cs::FieldInputs<any360::xdk::d3d_fields::kFillMode>>);
ANY360_D3D_CASE(field_826AF908, "Field_GetRenderState_FillMode", sub_82665790, State<xs::Field<any360::xdk::d3d_fields::kGetFillMode>, cs::FieldInputs<any360::xdk::d3d_fields::kGetFillMode>>);
ANY360_D3D_CASE(get_alpha_test, "GetRenderState_AlphaTestEnable", sub_826657D0, State<xs::GetRenderState<any360::xdk::D3dRenderStateRead::kAlphaTestEnable>, cs::RenderStateFields>);
ANY360_D3D_CASE(separate_alpha_blend, "separate alpha blend", __imp__sub_82665BE8, State<xs::SeparateAlphaBlend, cs::Blend>);
ANY360_D3D_CASE(alpha_func, "SetRenderState_AlphaFunc", __imp__sub_82665CE8, State<xs::AlphaFunc, cs::RenderStateFields>);
ANY360_D3D_CASE(get_alpha_func, "GetRenderState_AlphaFunc", sub_82665D08, State<xs::GetRenderState<any360::xdk::D3dRenderStateRead::kAlphaFunc>, cs::RenderStateFields>);
ANY360_D3D_CASE(get_blend_factor, "GetRenderState_BlendFactor", __imp__sub_82665DB0, State<xs::GetBlendFactor, cs::RenderStateFields>);
ANY360_D3D_CASE(z_write, "SetRenderState_ZWriteEnable", __imp__sub_82665E78, State<xs::ZWriteEnable, cs::RenderStateFields>);
ANY360_D3D_CASE(get_z_write, "GetRenderState_ZWriteEnable", sub_82665E98, State<xs::GetRenderState<any360::xdk::D3dRenderStateRead::kZWriteEnable>, cs::RenderStateFields>);
ANY360_D3D_CASE(field_826B0070, "Field_GetRenderState_ZFunc", sub_82665ED8, State<xs::Field<any360::xdk::d3d_fields::kGetZFunc>, cs::FieldInputs<any360::xdk::d3d_fields::kGetZFunc>>);
ANY360_D3D_CASE(field_826B00E8, "Field_GetRenderState_TwoSidedStencilMode", sub_82665F60, State<xs::Field<any360::xdk::d3d_fields::kGetTwoSidedStencilMode>, cs::FieldInputs<any360::xdk::d3d_fields::kGetTwoSidedStencilMode>>);
ANY360_D3D_CASE(field_826B00F8, "Field_SetRenderState_StencilFunc", __imp__sub_82665F70, State<xs::Field<any360::xdk::d3d_fields::kStencilFunc>, cs::FieldInputs<any360::xdk::d3d_fields::kStencilFunc>>);
ANY360_D3D_CASE(field_826B0118, "Field_GetRenderState_StencilFunc", sub_82665F90, State<xs::Field<any360::xdk::d3d_fields::kGetStencilFunc>, cs::FieldInputs<any360::xdk::d3d_fields::kGetStencilFunc>>);
ANY360_D3D_CASE(field_826B0150, "Field_GetRenderState_StencilFail", sub_82665FD0, State<xs::Field<any360::xdk::d3d_fields::kGetStencilFail>, cs::FieldInputs<any360::xdk::d3d_fields::kGetStencilFail>>);
ANY360_D3D_CASE(field_826B0188, "Field_GetRenderState_StencilZFail", sub_82666010, State<xs::Field<any360::xdk::d3d_fields::kGetStencilZFail>, cs::FieldInputs<any360::xdk::d3d_fields::kGetStencilZFail>>);
ANY360_D3D_CASE(field_826B0198, "Field_SetRenderState_StencilPass", __imp__sub_82666020, State<xs::Field<any360::xdk::d3d_fields::kStencilPass>, cs::FieldInputs<any360::xdk::d3d_fields::kStencilPass>>);
ANY360_D3D_CASE(field_826B01B8, "Field_GetRenderState_StencilPass", sub_82666040, State<xs::Field<any360::xdk::d3d_fields::kGetStencilPass>, cs::FieldInputs<any360::xdk::d3d_fields::kGetStencilPass>>);
ANY360_D3D_CASE(field_826B01C8, "Field_SetRenderState_CCW_StencilFunc", __imp__sub_82666050, State<xs::Field<any360::xdk::d3d_fields::kCcwStencilFunc>, cs::FieldInputs<any360::xdk::d3d_fields::kCcwStencilFunc>>);
ANY360_D3D_CASE(field_826B01E8, "Field_GetRenderState_CCW_StencilFunc", sub_82666070, State<xs::Field<any360::xdk::d3d_fields::kGetCcwStencilFunc>, cs::FieldInputs<any360::xdk::d3d_fields::kGetCcwStencilFunc>>);
ANY360_D3D_CASE(field_826B0220, "Field_GetRenderState_CCW_StencilFail", sub_826660B0, State<xs::Field<any360::xdk::d3d_fields::kGetCcwStencilFail>, cs::FieldInputs<any360::xdk::d3d_fields::kGetCcwStencilFail>>);
ANY360_D3D_CASE(field_826B0258, "Field_GetRenderState_CCW_StencilZFail", sub_826660F0, State<xs::Field<any360::xdk::d3d_fields::kGetCcwStencilZFail>, cs::FieldInputs<any360::xdk::d3d_fields::kGetCcwStencilZFail>>);
ANY360_D3D_CASE(field_826B0268, "Field_SetRenderState_CCW_StencilPass", __imp__sub_82666100, State<xs::Field<any360::xdk::d3d_fields::kCcwStencilPass>, cs::FieldInputs<any360::xdk::d3d_fields::kCcwStencilPass>>);
ANY360_D3D_CASE(field_826B0288, "Field_GetRenderState_CCW_StencilPass", sub_82666120, State<xs::Field<any360::xdk::d3d_fields::kGetCcwStencilPass>, cs::FieldInputs<any360::xdk::d3d_fields::kGetCcwStencilPass>>);
ANY360_D3D_CASE(slope_bias, "SetRenderState_SlopeScaleDepthBias", __imp__sub_82666248, State<xs::SlopeScaleDepthBias, cs::RenderStateFields>);
ANY360_D3D_CASE(depth_bias, "DepthBias", __imp__sub_82666310, State<xs::DepthBias, cs::DepthBias>);
ANY360_D3D_CASE(field_826B0530, "Field_SetRenderState_MultiSampleAntiAlias", __imp__sub_826663B8, State<xs::Field<any360::xdk::d3d_fields::kMultiSampleAntiAlias>, cs::FieldInputs<any360::xdk::d3d_fields::kMultiSampleAntiAlias>>);
ANY360_D3D_CASE(field_826B0550, "Field_GetRenderState_MultiSampleAntiAlias", sub_826663D8, State<xs::Field<any360::xdk::d3d_fields::kGetMultiSampleAntiAlias>, cs::FieldInputs<any360::xdk::d3d_fields::kGetMultiSampleAntiAlias>>);
ANY360_D3D_CASE(field_826B0A10, "Field_GetRenderState_Wrap1", sub_82666990, State<xs::Field<any360::xdk::d3d_fields::kGetWrap1>, cs::FieldInputs<any360::xdk::d3d_fields::kGetWrap1>>);
ANY360_D3D_CASE(field_826B0A20, "Field_GetRenderState_Wrap2", sub_826669A0, State<xs::Field<any360::xdk::d3d_fields::kGetWrap2>, cs::FieldInputs<any360::xdk::d3d_fields::kGetWrap2>>);
ANY360_D3D_CASE(field_826B0A30, "Field_GetRenderState_Wrap3", sub_826669B0, State<xs::Field<any360::xdk::d3d_fields::kGetWrap3>, cs::FieldInputs<any360::xdk::d3d_fields::kGetWrap3>>);
ANY360_D3D_CASE(field_826B0A50, "Field_GetRenderState_Wrap5", sub_826669D0, State<xs::Field<any360::xdk::d3d_fields::kGetWrap5>, cs::FieldInputs<any360::xdk::d3d_fields::kGetWrap5>>);
ANY360_D3D_CASE(field_826B0A70, "Field_GetRenderState_Wrap7", sub_826669F0, State<xs::Field<any360::xdk::d3d_fields::kGetWrap7>, cs::FieldInputs<any360::xdk::d3d_fields::kGetWrap7>>);
ANY360_D3D_CASE(viewport_enable, "ViewportEnable", __imp__sub_82666A50, State<xs::ViewportEnable, cs::ViewportEnable>);
ANY360_D3D_CASE(field_826B0E90, "Field_SetRenderState_PrimitiveResetEnable", __imp__sub_82666F40, State<xs::Field<any360::xdk::d3d_fields::kPrimitiveResetEnable>, cs::FieldInputs<any360::xdk::d3d_fields::kPrimitiveResetEnable>>);
ANY360_D3D_CASE(field_826B0EB0, "Field_GetRenderState_PrimitiveResetEnable", sub_82666F60, State<xs::Field<any360::xdk::d3d_fields::kGetPrimitiveResetEnable>, cs::FieldInputs<any360::xdk::d3d_fields::kGetPrimitiveResetEnable>>);
ANY360_D3D_CASE(field_826B0EE0, "Field_GetRenderState_PrimitiveResetIndex", sub_82666F88, State<xs::Field<any360::xdk::d3d_fields::kGetPrimitiveResetIndex>, cs::FieldInputs<any360::xdk::d3d_fields::kGetPrimitiveResetIndex>>);
ANY360_D3D_CASE(field_826B0EE8, "Field_SetRenderState_AlphaToMaskEnable", __imp__sub_82666F90, State<xs::Field<any360::xdk::d3d_fields::kAlphaToMaskEnable>, cs::FieldInputs<any360::xdk::d3d_fields::kAlphaToMaskEnable>>);
ANY360_D3D_CASE(field_826B0F08, "Field_GetRenderState_AlphaToMaskEnable", sub_82666FB0, State<xs::Field<any360::xdk::d3d_fields::kGetAlphaToMaskEnable>, cs::FieldInputs<any360::xdk::d3d_fields::kGetAlphaToMaskEnable>>);
ANY360_D3D_CASE(field_826B0F18, "Field_SetRenderState_AlphaToMaskOffsets", __imp__sub_82666FC0, State<xs::Field<any360::xdk::d3d_fields::kAlphaToMaskOffsets>, cs::FieldInputs<any360::xdk::d3d_fields::kAlphaToMaskOffsets>>);
ANY360_D3D_CASE(field_826B10A0, "Field_D3D_SetHiZControlBit3", __imp__sub_826670B0, State<xs::Field<any360::xdk::d3d_fields::kHiZControlBit3>, cs::FieldInputs<any360::xdk::d3d_fields::kHiZControlBit3>>);
ANY360_D3D_CASE(field_826B10C0, "Field_D3D_GetHiZControlBit3", sub_826670D0, State<xs::Field<any360::xdk::d3d_fields::kGetHiZControlBit3>, cs::FieldInputs<any360::xdk::d3d_fields::kGetHiZControlBit3>>);
ANY360_D3D_CASE(field_826B10D0, "Field_D3D_SetHiZControlBit2", __imp__sub_826670E0, State<xs::Field<any360::xdk::d3d_fields::kHiZControlBit2>, cs::FieldInputs<any360::xdk::d3d_fields::kHiZControlBit2>>);
ANY360_D3D_CASE(field_826B10F0, "Field_D3D_GetHiZControlBit2", sub_82667100, State<xs::Field<any360::xdk::d3d_fields::kGetHiZControlBit2>, cs::FieldInputs<any360::xdk::d3d_fields::kGetHiZControlBit2>>);
ANY360_D3D_CASE(field_826B1100, "Field_D3D_SetHiZControlBit5", __imp__sub_82667110, State<xs::Field<any360::xdk::d3d_fields::kHiZControlBit5>, cs::FieldInputs<any360::xdk::d3d_fields::kHiZControlBit5>>);
ANY360_D3D_CASE(field_826B1120, "Field_D3D_GetHiZControlBit5", __imp__sub_82667130, State<xs::Field<any360::xdk::d3d_fields::kGetHiZControlBit5>, cs::FieldInputs<any360::xdk::d3d_fields::kGetHiZControlBit5>>);
ANY360_D3D_CASE(field_826B1130, "Field_D3D_SetHiZControlByte1", __imp__sub_82667140, State<xs::Field<any360::xdk::d3d_fields::kHiZControlByte1>, cs::FieldInputs<any360::xdk::d3d_fields::kHiZControlByte1>>);
ANY360_D3D_CASE(field_826B14D0, "Field_GetSamplerState_MipFilter", sub_826674E0, State<xs::Field<any360::xdk::d3d_fields::kGetMipFilter>, cs::FieldInputs<any360::xdk::d3d_fields::kGetMipFilter>>);
ANY360_D3D_CASE(field_826B1890, "Field_GetSamplerState_BorderColor", sub_826678A0, State<xs::Field<any360::xdk::d3d_fields::kGetBorderColor>, cs::FieldInputs<any360::xdk::d3d_fields::kGetBorderColor>>);
ANY360_D3D_CASE(field_826B18E8, "Field_GetSamplerState_AddressU", __imp__sub_826678F8, State<xs::Field<any360::xdk::d3d_fields::kGetAddressU>, cs::FieldInputs<any360::xdk::d3d_fields::kGetAddressU>>);
ANY360_D3D_CASE(field_826B1938, "Field_GetSamplerState_AddressV", __imp__sub_82667948, State<xs::Field<any360::xdk::d3d_fields::kGetAddressV>, cs::FieldInputs<any360::xdk::d3d_fields::kGetAddressV>>);
ANY360_D3D_CASE(field_826B1988, "Field_GetSamplerState_AddressW", sub_82667998, State<xs::Field<any360::xdk::d3d_fields::kGetAddressW>, cs::FieldInputs<any360::xdk::d3d_fields::kGetAddressW>>);
ANY360_D3D_CASE(vertex_declaration, "SetVertexDeclaration", __imp__sub_82668050, State<xs::SetVertexDeclaration, cs::VertexDeclaration>);
ANY360_D3D_CASE(texture_dimensions, "Texture dimensions", __imp__sub_82670A80, State<xs::TextureDimensions, cs::TextureDimensionInputs>);
ANY360_D3D_CASE(format_block, "Format block", __imp__sub_82670E48, State<xs::FormatBlock, cs::FormatBlocks>);
ANY360_D3D_CASE(resource_type, "D3DResource GetType", __imp__sub_826786D0, State<xs::ResourceType, cs::ResourceTypes>);
ANY360_D3D_CASE(flush_range, "CPU range flush", __imp__sub_8268F160, State<xs::FlushCpuRange, cs::FlushRange>);
// The shader constant copy and the dirty uploads (bound with ANY360_XDK_BIND, command buffer cursor at device+40).
ANY360_D3D_CASE(set_shader_constants, "D3D set shader constants", __imp__sub_8266B808, SetShaderConstants);
ANY360_D3D_CASE(dirty_words, "D3D dirty words", __imp__sub_8268DB50, DirtyUpload<40, true>);
ANY360_D3D_CASE(dirty_constants, "D3D dirty constants", __imp__sub_8268DEF0, DirtyUpload<40, false>);
ANY360_D3D_CASE(blend_enable, "blend enable", __imp__sub_82665858, State<xs::BlendEnable, cs::Blend>);
ANY360_D3D_CASE(blend_color_source, "blend color source", __imp__sub_82665978, State<xs::BlendField<any360::xdk::D3dBlendField::kColorSource>, cs::Blend>);
ANY360_D3D_CASE(blend_color_operation, "blend color operation", __imp__sub_826658E8, State<xs::BlendField<any360::xdk::D3dBlendField::kColorOperation>, cs::Blend>);
ANY360_D3D_CASE(blend_color_destination, "blend color destination", __imp__sub_82665A08, State<xs::BlendField<any360::xdk::D3dBlendField::kColorDestination>, cs::Blend>);
ANY360_D3D_CASE(blend_alpha_source, "blend alpha source", __imp__sub_82665B08, State<xs::BlendField<any360::xdk::D3dBlendField::kAlphaSource>, cs::Blend>);
ANY360_D3D_CASE(blend_alpha_operation, "blend alpha operation", __imp__sub_82665A98, State<xs::BlendField<any360::xdk::D3dBlendField::kAlphaOperation>, cs::Blend>);
ANY360_D3D_CASE(blend_alpha_destination, "blend alpha destination", __imp__sub_82665B78, State<xs::BlendField<any360::xdk::D3dBlendField::kAlphaDestination>, cs::Blend>);
ANY360_D3D_CASE(blend_factor, "SetRenderState_BlendFactor", __imp__sub_82665D18, State<xs::BlendFactor, cs::RenderStateFields>);
ANY360_D3D_CASE(field_border_color, "Field_SetSamplerState_BorderColor", __imp__sub_82667850, State<xs::Field<any360::xdk::d3d_fields::kBorderColor>, cs::FieldInputs<any360::xdk::d3d_fields::kBorderColor>>);
ANY360_D3D_CASE(shader_constant_f4, "GpuBeginShaderConstantF4", __imp__sub_8266B6D0, State<xs::GpuBeginShaderConstantF4, cs::ShaderConstantF4Inputs>);
ANY360_D3D_CASE(reserve, "RingAlloc", __imp__sub_826809C8, State<xs::Reserve, cs::ReserveInputs>);
ANY360_D3D_CASE(texture_level_bytes, "Texture level bytes", __imp__sub_826710D0, State<xs::TextureLevelBytes32, cs::TextureLevelInputs>);
ANY360_D3D_CASE(vertex_buffer_unlock, "VertexBuffer Unlock", __imp__sub_82679470, State<xs::VertexBufferUnlock, cs::VertexBufferUnlocks>);
ANY360_D3D_CASE(sampler_min_filter, "sampler min filter", __imp__sub_82667190, State<xs::SamplerFilter<false>, cs::SamplerFilter>);
ANY360_D3D_CASE(sampler_lod_flag_1, "SetSamplerState LOD flag 1", __imp__sub_82667280, State<xs::SamplerLodFlag<1>, cs::SamplerStates>);
ANY360_D3D_CASE(sampler_mag_filter, "sampler mag filter", __imp__sub_82667318, State<xs::SamplerFilter<true>, cs::SamplerFilter>);
ANY360_D3D_CASE(sampler_lod_flag_0, "SetSamplerState LOD flag 0", __imp__sub_82667408, State<xs::SamplerLodFlag<0>, cs::SamplerStates>);
ANY360_D3D_CASE(field_mip_filter, "Field_SetSamplerState_MipFilter", __imp__sub_826674A0, State<xs::Field<any360::xdk::d3d_fields::kMipFilter>, cs::FieldInputs<any360::xdk::d3d_fields::kMipFilter>>);
ANY360_D3D_CASE(sampler_anisotropy, "SetSamplerState anisotropy", __imp__sub_82667590, State<xs::SamplerAnisotropy, cs::SamplerStates>);
ANY360_D3D_CASE(field_address_u, "Field_SetSamplerState_AddressU", __imp__sub_826678C0, State<xs::Field<any360::xdk::d3d_fields::kAddressU>, cs::FieldInputs<any360::xdk::d3d_fields::kAddressU>>);
ANY360_D3D_CASE(field_address_v, "Field_SetSamplerState_AddressV", __imp__sub_82667910, State<xs::Field<any360::xdk::d3d_fields::kAddressV>, cs::FieldInputs<any360::xdk::d3d_fields::kAddressV>>);
ANY360_D3D_CASE(field_address_w, "Field_SetSamplerState_AddressW", __imp__sub_82667960, State<xs::Field<any360::xdk::d3d_fields::kAddressW>, cs::FieldInputs<any360::xdk::d3d_fields::kAddressW>>);
ANY360_D3D_CASE(field_trilinear_threshold, "Field_SetSamplerState_TrilinearThreshold", __imp__sub_826679B0, State<xs::Field<any360::xdk::d3d_fields::kTrilinearThreshold>, cs::FieldInputs<any360::xdk::d3d_fields::kTrilinearThreshold>>);
ANY360_D3D_CASE(field_h_gradient, "Field_SetSamplerState_HGradientExpAdjust", __imp__sub_82667A08, State<xs::Field<any360::xdk::d3d_fields::kHGradientExpAdjust>, cs::FieldInputs<any360::xdk::d3d_fields::kHGradientExpAdjust>>);
ANY360_D3D_CASE(field_v_gradient, "Field_SetSamplerState_VGradientExpAdjust", __imp__sub_82667A60, State<xs::Field<any360::xdk::d3d_fields::kVGradientExpAdjust>, cs::FieldInputs<any360::xdk::d3d_fields::kVGradientExpAdjust>>);
ANY360_D3D_CASE(field_force_border_w, "Field_D3D_SetSamplerForceBorderWToMax", __imp__sub_82667AB8, State<xs::Field<any360::xdk::d3d_fields::kForceBorderWToMax>, cs::FieldInputs<any360::xdk::d3d_fields::kForceBorderWToMax>>);
ANY360_D3D_CASE(draw_vertices_up, "DrawVerticesUP", __imp__sub_82676C48, State<xs::DrawVerticesUp, cs::DrawUps>);
ANY360_D3D_CASE(shader_link, "LinkShaders", __imp__sub_8268E7C0, state::ShaderLinkWith<4, 0, 16, 10>);
}  // namespace

// D3DResource_AddRef and D3DResource_Release (Any360's d3d_draw handlers, their own code when one declines), behind
// tdu_d3d_natives too; Release calls sub_82678AF8 on a resource whose count reached 0.
#include "any360/host/d3d_draw.h"
extern "C" void sub_82678AF8(PPCContext& __restrict ctx, uint8_t* base);
#define TDU_BIND_D3D_DRAW(address, handler)                                            \
  extern "C" void __imp__sub_##address(PPCContext& __restrict ctx, uint8_t* base);    \
  extern "C" void sub_##address(PPCContext& __restrict ctx, uint8_t* base) {          \
    if (!REXCVAR_GET(tdu_d3d_natives)) return __imp__sub_##address(ctx, base);        \
    ::any360::host::rexglue::d3d_draw::handler(ctx, base, &__imp__sub_##address);     \
  }
TDU_BIND_D3D_DRAW(82679150, ResourceAddRefOrOriginal)
TDU_BIND_D3D_DRAW(826791C8, ResourceReleaseOrOriginal)
// D3DResource_LockCpu and D3DResource_Unlock, the kick (RingMakeSpace), BlockUntilIdle and the window scissor's packets
// (LockCpu needs Any360 0.1.1476 or later).
TDU_BIND_D3D_DRAW(82678CF8, ResourceLockOrOriginal)
TDU_BIND_D3D_DRAW(82678F30, ResourceUnlockOrOriginal)
TDU_BIND_D3D_DRAW(82680758, KickOrOriginal)
TDU_BIND_D3D_DRAW(82680AF8, BlockUntilIdleOrOriginal)
TDU_BIND_D3D_DRAW(82665460, WindowScissorPacketsOrOriginal)
// D3D_LinkShaders in this runtime's form (r4 to r7, the no-link byte 0, the counts at +16, 10 outputs).
extern "C" void sub_8268E7C0(PPCContext& __restrict ctx, uint8_t* base) {
  if (!REXCVAR_GET(tdu_d3d_natives)) return __imp__sub_8268E7C0(ctx, base);
  ::any360::host::rexglue::d3d_draw::LinkShadersWith<4, 0, 16, 10>(ctx, base, &__imp__sub_8268E7C0);
}
[[maybe_unused]] static const bool kDestroyResourceSet =
    (::any360::host::rexglue::d3d_draw::g_runtime.destroy_resource = &sub_82678AF8, true);
namespace {
using namespace any360::host::rexglue::d3d;
ANY360_D3D_CASE(resource_addref, "Resource AddRef", __imp__sub_82679150, state::ResourceRefCountCase<false>);
ANY360_D3D_CASE(resource_release, "Resource Release", __imp__sub_826791C8, state::ResourceRefCountCase<true>);
}  // namespace
