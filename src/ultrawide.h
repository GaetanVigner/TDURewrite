// The title's view in the window's shape (src/ultrawide.cpp).
#pragma once

#include <cstdint>

namespace tdu {

void SetWindowSize(uint32_t width, uint32_t height);
void StartUltrawide();  // the title's image in memory; nothing unless --tdu_ultrawide (the default) and a known image
void StopUltrawide();

}  // namespace tdu
