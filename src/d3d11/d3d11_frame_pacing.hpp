#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>

namespace dxmt {

class AdaptiveFramePacing {
public:
  double
  frameDuration(uint32_t sync_interval, double display_refresh_rate, double game_refresh_rate) {
    if (!std::isfinite(display_refresh_rate) || display_refresh_rate <= 1.0 || display_refresh_rate > 1000.0 ||
        !std::isfinite(game_refresh_rate) || game_refresh_rate <= 1.0)
      return 0.0;

    if (sync_interval != sync_interval_ || std::abs(display_refresh_rate - display_refresh_rate_) > 0.01 ||
        std::abs(game_refresh_rate - game_refresh_rate_) > 0.01) {
      sync_interval_ = sync_interval;
      display_refresh_rate_ = display_refresh_rate;
      game_refresh_rate_ = game_refresh_rate;
      fractional_ticks_ = 0.0;
    }

    // A zero interval is the game's uncapped mode. Keep it bounded by the
    // display so rendering faster than scanout does not grow the frame queue.
    if (!sync_interval)
      return 1.0 / display_refresh_rate;

    double desired_ticks = display_refresh_rate * sync_interval / game_refresh_rate;
    if (desired_ticks <= 1.0)
      return 1.0 / display_refresh_rate;

    // Preserve the average game rate on displays where it is not an integer
    // divisor. For example, 60 FPS on 144 Hz uses a 2,2,3,2,3 cadence.
    const double nearest_ticks = std::round(desired_ticks);
    if (std::abs(desired_ticks - nearest_ticks) < 0.0001)
      desired_ticks = nearest_ticks;

    fractional_ticks_ += desired_ticks;
    double display_ticks = std::floor(fractional_ticks_ + 0.0000001);
    fractional_ticks_ -= display_ticks;
    display_ticks = std::max(display_ticks, 1.0);
    return display_ticks / display_refresh_rate;
  }

private:
  uint32_t sync_interval_ = std::numeric_limits<uint32_t>::max();
  double display_refresh_rate_ = 0.0;
  double game_refresh_rate_ = 0.0;
  double fractional_ticks_ = 0.0;
};

} // namespace dxmt
