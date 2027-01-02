#pragma once

namespace tdu {

// With any360_gpu set, the GPU goes through Any360 instead of the runtime's. Call before the title's first Vd* call
// (OnPostSetup). True when its frames are drawn in the game's window.
bool StartAny360GraphicsIfAsked();

}  // namespace tdu
