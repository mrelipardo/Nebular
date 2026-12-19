Nebular — Board Pinout (current)

This document lists the GPIO pins used by the refactored Nebular firmware and their purposes (as implemented in `include/hal.h`).

Notes
- ESP32-S3 target: pin numbers below are ESP32 GPIO numbers used in the codebase.
- `include/hal.h` is authoritative for pin mappings in this refactor.

=== HAL / config-defined pins (current) ===
- `USB_MIDI_PIN1` = 19
  - Purpose: USB MIDI / data line 1 (GPIO19).
- `USB_MIDI_PIN2` = 20
  - Purpose: USB MIDI / data line 2 (GPIO20).

- `AUDIO_DAC_PIN` = 42
  - Purpose: audio PDM output (named `AUDIO_DAC_PIN` for compatibility with existing audio wrapper). Update audio code if using non-DAC PDM.

- `I2C_SDA_PIN` = 17
- `I2C_SCL_PIN` = 18
  - Purpose: SSD1306 I2C pins (display).

- `VCA_LED_PIN` = 22
  - Purpose: activity / record LEDs.

- `TEMPERMENT_BUTTON_PIN` = 26
  - Purpose: temperment / mode button (digital input with pullup).

- `GLIDE_PIN` = 38
- `SHIFT_BUTTON_PIN` = 39
  - Purpose: glide/shift controls.

- `ENCODER_A_PIN` = 47
- `ENCODER_B_PIN` = 48
- `ENCODER_BUTTON_PIN` = 41
  - Purpose: rotary encoder signals and push button.

- `IR_OUT_PIN` = -1 (disabled)
  - Purpose: IR output not used by default; set to a GPIO to enable.

- `KEY_STROBE_PIN` = 24
  - Purpose: key strobe output for compatibility with legacy scanning code.

- `KEY_TOUCH_PINS` (12 touch inputs)
  - Mapping (index -> GPIO): keys 1..12 -> GPIOs 3,4,5,6,7,8,9,10,11,12,13,14
  - Purpose: touch pads read via `touchRead()` in `src/keys.cpp`.

- Potentiometers (ADC):
  - `POT_WAVE_PIN` = 15
  - `POT_LFO_PIN` = 16
  - `POT_ARP_PIN` = 21

=== Key / Input summary ===
- Touch keys: GPIO 3..14 (12 touch inputs)
- No extra digital fallback keys — extras removed in this refactor.
- Key strobe (output): GPIO 24

=== LEDs and outputs ===
- Audio PDM (named `AUDIO_DAC_PIN`): GPIO 42
- LFO LED: GPIO 22
- Record LED: GPIO 23

=== Encoder & MIDI ===
- Encoder A/B: GPIO 47 / GPIO 48
- Encoder push: GPIO 41
- MIDI (hardware input not yet mapped in code): GPIO 44 may be available if needed.

=== Notes & recommendations ===
- The refactor removed the 2 extra digital fallback keys; only touch pads are scanned now. If you want physical buttons as additional keys, add `KEY_EXTRA_PINS` and update `src/keys.cpp` to scan them.
- Ensure analog pots are wired to GPIO 15/16/21 and are not sharing pins with touch pads.
- Many legacy files still use literal pin numbers; prefer using `include/hal.h` macros when changing hardware.

Generated from repository sources on 2026-05-12. If any pins differ on your hardware, tell me which board variant to adjust mappings accordingly.
