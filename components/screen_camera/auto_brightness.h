#pragma once
// The screen's brightness from the room's light level (the setting "Camera auto brightness"): how much of the brightness
// the person set the glass gives (tessera::backlight, plugin API 0.37), and when it moves. Plain C++ without ESPHome,
// tested on its own (tests/test_auto_brightness.cpp).
//
// An eye sees light in ratios, so the part goes by the logarithm of the light level: LOWEST at DARK_LUX and below,
// everything at BRIGHT_LUX and above. Those are lux as this camera reads them, which is far below a lux meter: nine days
// of a Guition 10.1 (OV02C10) read 0 to 0.5 in a dark room, 2 to 4 in the evening with a lamp on, and 13 to 17 around
// noon in December.
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace esphome::screen_camera {

// The setting, in the order of its options (plugin.yaml).
enum class AutoBrightness : uint8_t { OFF = 0, STANDBY = 1, AWAKE = 2, ALWAYS = 3 };
constexpr bool dims_awake(AutoBrightness when) { return when == AutoBrightness::AWAKE || when == AutoBrightness::ALWAYS; }
constexpr bool dims_standby(AutoBrightness when) { return when == AutoBrightness::STANDBY || when == AutoBrightness::ALWAYS; }

class RoomBrightness {
 public:
  static constexpr float DARK_LUX = 0.5f, BRIGHT_LUX = 15.0f;
  static constexpr int LOWEST = 20, WHOLE = 100;
  // A step smaller than this is left alone, so a cloud or the screen's own glow does not make the glass breathe.
  static constexpr int STEP = 6;
  // How far a second goes towards what the camera reads now: a lamp counts within a few seconds, someone who walks past
  // hardly at all.
  static constexpr float PACE = 0.2f;

  // The light level of this second. True when the part changed.
  bool sample(float lux) {
    const float now = std::log(std::clamp(lux, DARK_LUX, BRIGHT_LUX));
    level_ = known_ ? level_ + PACE * (now - level_) : now;
    const float bright = (level_ - std::log(DARK_LUX)) / (std::log(BRIGHT_LUX) - std::log(DARK_LUX));
    const int part = LOWEST + static_cast<int>(std::lround(bright * (WHOLE - LOWEST)));
    // The two ends are always reached, or a bright room would stay a step short of the brightness that was set.
    const bool end = part == LOWEST || part == WHOLE;
    if (known_ && (part == part_ || (!end && std::abs(part - part_) < STEP))) return false;
    known_ = true;
    part_ = part;
    return true;
  }
  // Measuring stopped: the next light level counts at once.
  void reset() { *this = RoomBrightness{}; }
  // How much of the set brightness, in percent; everything until the first light level.
  int part() const { return part_; }

 private:
  bool known_ = false;
  float level_ = 0;  // the logarithm of the light level, smoothed
  int part_ = WHOLE;
};

}  // namespace esphome::screen_camera
