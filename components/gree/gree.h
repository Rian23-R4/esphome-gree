#pragma once

#include "esphome/components/climate_ir/climate_ir.h"

namespace esphome::gree {

// Values for GREE IR Controllers
// Temperature
static constexpr uint8_t GREE_TEMP_MIN = 16;  // Celsius
static constexpr uint8_t GREE_TEMP_MAX = 30;  // Celsius

// Modes
static constexpr uint8_t GREE_MODE_AUTO = 0x00;
static constexpr uint8_t GREE_MODE_COOL = 0x01;
static constexpr uint8_t GREE_MODE_HEAT = 0x04;
static constexpr uint8_t GREE_MODE_DRY = 0x02;
static constexpr uint8_t GREE_MODE_FAN = 0x03;

static constexpr uint8_t GREE_MODE_OFF = 0x00;
static constexpr uint8_t GREE_MODE_ON = 0x08;

// Fan Speed
static constexpr uint8_t GREE_FAN_AUTO = 0x00;
static constexpr uint8_t GREE_FAN_1 = 0x10;
static constexpr uint8_t GREE_FAN_2 = 0x20;
static constexpr uint8_t GREE_FAN_3 = 0x30;

// IR Transmission
static constexpr uint32_t GREE_IR_FREQUENCY = 38000;
static constexpr uint32_t GREE_HEADER_MARK = 9000;
static constexpr uint32_t GREE_HEADER_SPACE = 4000;
static constexpr uint32_t GREE_BIT_MARK = 620;
static constexpr uint32_t GREE_ONE_SPACE = 1600;
static constexpr uint32_t GREE_ZERO_SPACE = 540;
static constexpr uint32_t GREE_MESSAGE_SPACE = 19000;

// Timing specific for YAC features (I-Feel mode)
static constexpr uint32_t GREE_YAC_HEADER_MARK = 6000;
static constexpr uint32_t GREE_YAC_HEADER_SPACE = 3000;
static constexpr uint32_t GREE_YAC_BIT_MARK = 650;

// Timing specific to YAC1FB9
static constexpr uint32_t GREE_YAC1FB9_HEADER_SPACE = 4500;
static constexpr uint32_t GREE_YAC1FB9_MESSAGE_SPACE = 19980;

// State Frame size
static constexpr uint8_t GREE_STATE_FRAME_SIZE = 8;

// Only available on YAN
// Vertical air directions. Note that these cannot be set on all heat pumps
static constexpr uint8_t GREE_VDIR_AUTO = 0x00;
static constexpr uint8_t GREE_VDIR_MANUAL = 0x00;
static constexpr uint8_t GREE_VDIR_SWING = 0x01;
static constexpr uint8_t GREE_VDIR_UP = 0x02;
static constexpr uint8_t GREE_VDIR_MUP = 0x03;
static constexpr uint8_t GREE_VDIR_MIDDLE = 0x04;
static constexpr uint8_t GREE_VDIR_MDOWN = 0x05;
static constexpr uint8_t GREE_VDIR_DOWN = 0x06;

// Only available on YAC/YAG
// Horizontal air directions. Note that these cannot be set on all heat pumps
static constexpr uint8_t GREE_HDIR_AUTO = 0x00;
static constexpr uint8_t GREE_HDIR_MANUAL = 0x00;
static constexpr uint8_t GREE_HDIR_SWING = 0x01;
static constexpr uint8_t GREE_HDIR_LEFT = 0x02;
static constexpr uint8_t GREE_HDIR_MLEFT = 0x03;
static constexpr uint8_t GREE_HDIR_MIDDLE = 0x04;
static constexpr uint8_t GREE_HDIR_MRIGHT = 0x05;
static constexpr uint8_t GREE_HDIR_RIGHT = 0x06;

// Only available on YX1FF
// Turbo (high) fan mode + sleep preset mode
static constexpr uint8_t GREE_FAN_TURBO = 0x80;
static constexpr uint8_t GREE_FAN_TURBO_BIT = 0x10;
static constexpr uint8_t GREE_PRESET_NONE = 0x00;
static constexpr uint8_t GREE_PRESET_SLEEP = 0x01;
static constexpr uint8_t GREE_PRESET_SLEEP_BIT = 0x80;
static constexpr uint8_t GREE_PRESET_ECO = 0x02;
// Official Gree Econo bit ("SE" on the display): byte 7, bit 2.
static constexpr uint8_t GREE_PRESET_ECO_BIT = 0x04;

// DRED (demand response power limitation) levels, YAW1F/YX1F remote family.
static constexpr uint8_t GREE_DRED_OFF = 0;
static constexpr uint8_t GREE_DRED_D3 = 1;  // ~75% power cap
static constexpr uint8_t GREE_DRED_D2 = 2;  // ~50% power cap

// DRED inter-frame gaps (empirically required on YAC1FB9-family units).
static constexpr uint32_t GREE_DRED_BURST_GAP = 40;    // ms between state frame and DRED frame
static constexpr uint32_t GREE_DRED_SETTLE_DELAY = 3000;  // ms after switching eco off, before DRED burst

// Mode bits stored in remote_state[2] bits 4..7 for YAN/YAA/YAC/YAC1FB9.
static constexpr uint8_t GREE_MODE_BIT_TURBO = 0x10;
static constexpr uint8_t GREE_MODE_BIT_LIGHT = 0x20;
static constexpr uint8_t GREE_MODE_BIT_HEALTH = 0x40;
static constexpr uint8_t GREE_MODE_BIT_XFAN = 0x80;

// Model codes
enum Model : uint8_t { GREE_GENERIC, GREE_YAN, GREE_YAA, GREE_YAC, GREE_YAC1FB9, GREE_YX1FF, GREE_YAG };

class GreeClimate final : public climate_ir::ClimateIR {
 public:
  GreeClimate()
      : climate_ir::ClimateIR(GREE_TEMP_MIN, GREE_TEMP_MAX, 1.0f, true, true,
                              {climate::CLIMATE_FAN_AUTO, climate::CLIMATE_FAN_LOW, climate::CLIMATE_FAN_MEDIUM,
                               climate::CLIMATE_FAN_HIGH},
                              {climate::CLIMATE_SWING_OFF, climate::CLIMATE_SWING_VERTICAL,
                               climate::CLIMATE_SWING_HORIZONTAL, climate::CLIMATE_SWING_BOTH}) {}

  void set_model(Model model);
  void set_mode_bit(uint8_t bit_mask, bool enabled);
  // Extra YAW1F remote functions (see PROTOCOL.md / vault capture 29 Des 2026).
  bool get_sleep() const { return this->sleep_; }
  void set_sleep(bool sleep);
  bool get_ifeel() const { return this->ifeel_; }
  void set_ifeel(bool ifeel);
  bool get_light() const { return (this->mode_bits_ & GREE_MODE_BIT_LIGHT) != 0; }
  // Vertical vane position (YAW1F 10 positions: 0 last, 1 auto, 2..7, 9, 11).
  void set_vane(uint8_t vane) { this->vane_ = vane; }
  uint8_t get_vane() const { return this->vane_; }
  void send_state() { this->transmit_state(); }
  void set_light(bool light) { this->set_mode_bit(GREE_MODE_BIT_LIGHT, light); }
  // Auto Clean: unit must be OFF; sends the OFF state frame then the C frame
  // 00 08 00 a0 00 00 00 20 (MODE+FAN held 5 s on the remote).
  void send_auto_clean();
  // Enables the Eco (SE) / Away (DRED d2) / Boost (DRED d3) presets.
  void set_dred_support(bool support);

  void control(const climate::ClimateCall &call) override;

 protected:
  // Transmit via IR the state of this climate controller.
  void transmit_state() override;

  uint8_t operation_mode_();
  uint8_t fan_speed_();
  uint8_t horizontal_swing_();
  uint8_t vertical_swing_();
  uint8_t temperature_();
  uint8_t preset_();

  // Send an arbitrary 8-byte Gree state frame (canonical timings).
  void send_gree_frame_(const uint8_t state[GREE_STATE_FRAME_SIZE]);
  // Send the 2-packet DRED burst: [remote-family state frame, DRED frame C].
  void transmit_dred_state_();
  // Sequences (SE and DRED are mutually exclusive on these units).
  void start_dred_sequence_(uint8_t level);
  void start_eco_sequence_();
  void start_none_sequence_();

  Model model_{};
  uint8_t mode_bits_{GREE_MODE_BIT_LIGHT};  // The display light is on until a switch says otherwise

  bool sleep_{false};
  uint8_t vane_{0};
  bool ifeel_{false};
  bool dred_support_{false};
  uint8_t dred_level_{GREE_DRED_OFF};
};

}  // namespace esphome::gree
