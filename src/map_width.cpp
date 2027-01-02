// The map in ultrawide. TDU works out on the CPU where a place on the map is on the screen (sub_82B34EB8, 0 to 1 over
// the 3D camera's whole width) and draws its icons there in the 2D pass. In a wide window src/ultrawide.cpp narrows that pass to a
// 16:9 area in the middle, which pulled the icons to the centre and squashed them. These hooks turn the one into the
// other, by the width set there (nothing changes in 16:9), and mark what may be drawn beside the 2D pass.
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include <rex/ppc/context.h>
#include <rex/system/kernel_state.h>

#include "any360/gfx/vulkan/fill_window.h"

namespace {

// The part of the screen's width the 2D pass has: src/ultrawide.cpp's rectangle (x, y, width, height), 1 without it.
double PassWidth() {
  if (!any360::gfx::vk::g_fill_window.on) return 1.0;
  static const uint8_t* const base = rex::system::kernel_state()->memory()->virtual_membase();
  uint32_t bits;
  std::memcpy(&bits, base + 0x823D5908, 4);
  const float width = std::bit_cast<float>(_byteswap_ulong(bits));
  return width > 0.2f && width < 0.999f ? double(width) : 1.0;
}

double ToPass(double x, double width) { return double(float((x - 0.5) / width + 0.5)); }
double Mark() { return double(std::bit_cast<float>(any360::gfx::vk::kFullWidthMark)); }

}  // namespace

// A place's x on the screen, as the 2D pass has it (sub_82B34EB8, and sub_82B352E0 for the map's menu): the icons, the selection and the cursor tests use it.
void tdu_map_to_pass(PPCRegister& x) {
  const double width = PassWidth();
  if (width < 1.0) x.f64 = ToPass(x.f64, width);
}

// The cursor's x in the 2D pass, as the 3D camera has it: which place is under it.
void tdu_map_from_pass(PPCRegister& x) {
  const double width = PassWidth();
  if (width < 1.0) x.f64 = double(float((x.f64 - 0.5) * width + 0.5));
}

// The z of the icons' corners.
void tdu_map_icon_z(PPCRegister& z) {
  if (PassWidth() < 1.0) z.f64 = Mark();
}
