#include "../src/d3d11/d3d11_frame_pacing.hpp"

#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>

namespace {

double averageFrameRate(double display_rate, uint32_t sync_interval) {
  dxmt::AdaptiveFramePacing pacing;
  double total_duration = 0.0;
  constexpr uint32_t kFrameCount = 600;
  for (uint32_t frame = 0; frame < kFrameCount; frame++)
    total_duration += pacing.frameDuration(sync_interval, display_rate, 60.0);
  return kFrameCount / total_duration;
}

bool closeTo(double actual, double expected) {
  return std::abs(actual - expected) < 0.001;
}

} // namespace

int main() {
  constexpr std::array<double, 6> kDisplayRates = {30.0,  60.0,  120.0,
                                                   144.0, 180.0, 240.0};

  for (double display_rate : kDisplayRates) {
    assert(closeTo(averageFrameRate(display_rate, 0), display_rate));
    assert(closeTo(averageFrameRate(display_rate, 1),
                   std::min(display_rate, 60.0)));
    assert(closeTo(averageFrameRate(display_rate, 2),
                   std::min(display_rate, 30.0)));
  }

  dxmt::AdaptiveFramePacing invalid;
  assert(invalid.frameDuration(1, 0.0, 60.0) == 0.0);
  assert(invalid.frameDuration(1, std::numeric_limits<double>::infinity(),
                               60.0) == 0.0);
  assert(invalid.frameDuration(1, std::numeric_limits<double>::max(), 60.0) ==
         0.0);
  return 0;
}
