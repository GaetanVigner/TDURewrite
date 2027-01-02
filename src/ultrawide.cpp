// Ultrawide: the title renders in its window's shape, followed while it runs. In a window wider than 16:9:
//   1. its shared 16:9 value and its three cameras get the window's aspect ratio, so it renders and culls for it;
//   2. its 2D pass gets a rectangle of its own, 16:9 in the middle, so the HUD and menus keep their shape (the original
//      one is shared with full-screen effects, which stay full width);
//   3. the frame fills the window, without black bars.
// In 16:9 and narrower windows nothing of this is on. The title sets some of these values again, hence the thread.
#include "ultrawide.h"

#include <algorithm>
#include <atomic>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstring>
#include <thread>

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/system/kernel_state.h>

#include "any360/gfx/vulkan/fill_window.h"

REXCVAR_DEFINE_BOOL(tdu_ultrawide, true, "GPU",
                    "TDU: in a window wider than 16:9 the game shows more at the sides (off: 16:9 with black bars)");

namespace {

constexpr float kNarrow = 16.0f / 9.0f;
constexpr uint32_t kAspect = 0x823B017C;                                // the title's shared 16:9 value
constexpr uint32_t kCameras[] = {0x831F8D04, 0x831FC964, 0x831FD6D4};   // their aspect ratios
constexpr uint32_t kSharedRect = 0x831FC92C;
constexpr uint32_t kOwnRect = 0x823D5900;                               // padding after .pdata, 32 bytes of zeros
constexpr uint32_t kRectUsers[] = {0x831FCA3C, 0x83201EF8};             // the 2D pass and its definition

std::atomic<float> g_window{0.0f};
std::atomic<bool> g_stop{false};
std::thread g_thread;
uint8_t* g_base = nullptr;

uint32_t Load(uint32_t at) {
  return _byteswap_ulong(std::atomic_ref(*reinterpret_cast<uint32_t*>(g_base + at)).load(std::memory_order_relaxed));
}
void Store(uint32_t at, uint32_t value) {
  std::atomic_ref(*reinterpret_cast<uint32_t*>(g_base + at)).store(_byteswap_ulong(value), std::memory_order_release);
}
float LoadF(uint32_t at) { return std::bit_cast<float>(Load(at)); }
void StoreF(uint32_t at, float value) {
  if (LoadF(at) != value) Store(at, std::bit_cast<uint32_t>(value));
}
bool Near(float a, float b) { return std::abs(a - b) < 1e-4f; }

void Apply(float wide, float last) {
  StoreF(kAspect, wide);
  for (const uint32_t camera : kCameras) {
    const float now = LoadF(camera);
    if (Near(now, kNarrow) || Near(now, last)) StoreF(camera, wide);  // other values are the title's own
  }
  const float part = kNarrow / wide;
  StoreF(kOwnRect, (1.0f - part) / 2);
  StoreF(kOwnRect + 4, 0.0f);
  StoreF(kOwnRect + 8, part);
  StoreF(kOwnRect + 12, 1.0f);
  for (const uint32_t user : kRectUsers) {
    if (Load(user) != kSharedRect) continue;
    for (uint32_t i = 16; i < 32; i += 4) Store(kOwnRect + i, Load(kSharedRect + i));
    Store(user, kOwnRect);
  }
  // The bars go once the 2D pass has its rectangle, so the HUD is never stretched.
  const bool fill = wide > kNarrow + 0.002f && Load(kRectUsers[0]) == kOwnRect;
  if (any360::gfx::vk::g_fill_window.on.exchange(fill) != fill) {
    REXLOG_INFO("TDU: {} (aspect ratio {:.3f})", fill ? "ultrawide on" : "16:9 picture", wide);
  }
}

void Follow() {
  float wide = kNarrow, last = kNarrow;
  while (!g_stop) {
    const float want = std::max(g_window.load(), kNarrow);
    if (std::abs(want - wide) > 0.002f) {
      last = wide;
      wide = want;
    }
    Apply(wide, last);
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
  }
}

}  // namespace

namespace tdu {

void SetWindowSize(uint32_t width, uint32_t height) {
  if (width && height) g_window = float(width) / float(height);  // a minimized window has none
}

void StartUltrawide() {
  if (!REXCVAR_GET(tdu_ultrawide) || g_thread.joinable()) return;
  auto* const memory = rex::system::kernel_state()->memory();
  g_base = memory->virtual_membase();
  bool known = Near(LoadF(kAspect), kNarrow);
  for (uint32_t i = 0; i < 32; i += 4) known = known && Load(kOwnRect + i) == 0;
  if (!known) {
    REXLOG_ERROR("TDU: another version of the game, ultrawide stays off");
    return;
  }
  constexpr uint32_t kReadWrite = rex::memory::kMemoryProtectRead | rex::memory::kMemoryProtectWrite;
  for (const uint32_t at : {kAspect, kOwnRect}) {  // the image's read-only part
    if (!memory->LookupHeap(at)->Protect(at & ~0xFFFu, 0x1000, kReadWrite)) {
      REXLOG_ERROR("TDU: {:08X} stays read-only, ultrawide stays off", at);
      return;
    }
  }
  g_thread = std::thread(Follow);
}

void StopUltrawide() {
  g_stop = true;
  if (g_thread.joinable()) g_thread.join();
}

}  // namespace tdu
