// Videos in their own shape in ultrawide. TDU fits a video to the screen's aspect ratio (0x823B017C) with black bars,
// inside its 2D pass. The ultrawide helper widens that value for the 3D cameras and already narrows the 2D pass to a
// 16:9 area in the middle: fitted to the wide value too, a video was narrowed twice.
#include <rex/ppc/context.h>

// The midasm hook: f0 is the screen's aspect ratio. 16:9 and 4:3 are left as they are.
void tdu_video_shape(PPCRegister& f0) {
  constexpr double kWide = double(16.0f / 9.0f);
  if (f0.f64 > kWide + 0.001) f0.f64 = kWide;
}
