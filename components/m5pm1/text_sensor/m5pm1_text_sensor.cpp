#include "m5pm1_text_sensor.h"
#include "esphome/core/log.h"

namespace esphome {
namespace m5pm1 {

static const char *const TAG = "m5pm1.text_sensor";

// Several sources can be valid at once: an external input wins over the battery.
static const char *power_source_to_string(uint8_t flags) {
  if (flags & PWR_SRC_5VIN)
    return "5VIN";
  if (flags & PWR_SRC_5VINOUT)
    return "5VINOUT";
  if (flags & PWR_SRC_BAT)
    return "Battery";
  return "Unknown";
}

void M5PM1TextSensor::update() {
  if (this->type_ == TEXT_POWER_SOURCE) {
    uint8_t flags = 0;
    if (this->parent_->get_power_source(&flags))
      this->publish_state(power_source_to_string(flags));
  } else {  // TEXT_WAKE_SOURCE
    uint8_t flags = 0;
    if (!this->parent_->get_wake_source(&flags))
      return;
    std::string result;
    static const char *const NAMES[7] = {"timer",   "vin",     "power_button", "reset_button",
                                          "cmd_rst", "ext_gpio", "5vinout"};
    for (int i = 0; i < 7; i++) {
      if (flags & (1 << i)) {
        if (!result.empty())
          result += ",";
        result += NAMES[i];
      }
    }
    if (result.empty())
      result = "none";
    this->publish_state(result);
  }
}

void M5PM1TextSensor::dump_config() { LOG_TEXT_SENSOR("", "M5PM1 Text Sensor", this); }

}  // namespace m5pm1
}  // namespace esphome
