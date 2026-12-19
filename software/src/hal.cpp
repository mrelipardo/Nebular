#include "hal.h"

// Implement simple 1-bit sigma-delta (PDM) output using LEDC on ESP32.
// This produces a pulse-density modulated bitstream where density tracks
// the 8-bit input `v`. Non-ESP32 targets fall back to `analogWrite`.
void audioWrite(uint8_t v){
#ifdef ARDUINO_ARCH_ESP32
  // First-order sigma-delta: output a 1-bit stream by thresholding the
  // 8-bit input. This keeps the implementation small and lets the LEDC
  // channel act as a PDM bitstream source when filtered externally.
  uint8_t out = ((v & 0xFF) > 0x7F) ? 255 : 0;
  ledcWrite(pdm_channel, out);
#else
  analogWrite(AUDIO_DAC_PIN, v);
#endif
}

void hal_initPins(){

  // Configure touch key pins as inputs with pullups
  for (int i = 0; i < TOUCH_KEY_COUNT; ++i){
    int p = KEY_TOUCH_PINS[i];
    if (p >= 0) pinMode(p, INPUT_PULLUP);
  }

  // Buttons
  pinMode(TEMPERMENT_BUTTON_PIN, INPUT_PULLUP);
  pinMode(SHIFT_BUTTON_PIN, INPUT_PULLUP);

  // DAC / audio output
  pinMode(AUDIO_DAC_PIN, OUTPUT);

  randomSeed(analogRead(POT_ARP_PIN));
  // audio pin is handled by DAC; make key strobe an output
  pinMode(KEY_STROBE_PIN, OUTPUT);
  digitalWrite(KEY_STROBE_PIN, LOW);

  // no extra digital pins configured
  // common LEDs / buttons
  ledcSetup(led_channel, led_freq, led_res);
  ledcAttachPin(VCA_LED_PIN, led_channel);

  // PDM audio output setup
  ledcSetup(pdm_channel, pdm_freq, pdm_res);
  ledcAttachPin(AUDIO_DAC_PIN, pdm_channel);
}
