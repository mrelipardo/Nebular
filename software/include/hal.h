#ifndef HAL_H
#define HAL_H

#include <Arduino.h>

// ESP32-S3 pin mapping (adjust as needed)
// USB MIDI / Data
#define USB_MIDI_PIN1 19
#define USB_MIDI_PIN2 20
#define MIDI_IN 44

// Audio PDM
#define AUDIO_DAC_PIN 42

// Display SSD1306 (I2C)
#define I2C_SDA_PIN 17
#define I2C_SCL_PIN 18

// LEDs (chosen to avoid touch pins)
#define VCA_LED_PIN 22

// Buttons (avoid UART pins)
#define TEMPERMENT_BUTTON_PIN 26

// Glide / Shift (Glide, Shift button)
#define GLIDE_PIN 38
#define SHIFT_BUTTON_PIN 39

// Encoder
#define ENCODER_A_PIN 47
#define ENCODER_B_PIN 48
#define ENCODER_BUTTON_PIN 41

// IR output (not used on current hardware by default). Set to -1 to disable.
#define IR_OUT_PIN -1

// Key strobe pin (replaces PORTB bit manipulations)
#define KEY_STROBE_PIN 24

// Provide a simple pgm_read_byte compatibility macro for legacy code
#ifndef pgm_read_byte
#define pgm_read_byte(addr) (*(addr))
#endif

// Key mapping: 12 touch pins (GPIO 3..14)
#define KEY_TOUCH_1 3
#define KEY_TOUCH_2 4
#define KEY_TOUCH_3 5
#define KEY_TOUCH_4 6
#define KEY_TOUCH_5 7
#define KEY_TOUCH_6 8
#define KEY_TOUCH_7 9
#define KEY_TOUCH_8 10
#define KEY_TOUCH_9 11
#define KEY_TOUCH_10 12
#define KEY_TOUCH_11 13
#define KEY_TOUCH_12 14

static const int KEY_TOUCH_PINS[12] = {
  KEY_TOUCH_1, 
  KEY_TOUCH_2, 
  KEY_TOUCH_3, 
  KEY_TOUCH_4, 
  KEY_TOUCH_5, 
  KEY_TOUCH_6, 
  KEY_TOUCH_7, 
  KEY_TOUCH_8, 
  KEY_TOUCH_9, 
  KEY_TOUCH_10, 
  KEY_TOUCH_11, 
  KEY_TOUCH_12
};

// ADC / pot pin assignments (use these macros in code so wiring can be changed centrally)
#define POT_WAVE_PIN 15
#define POT_LFO_PIN 16
#define POT_ARP_PIN 21

// Counts
#define TOUCH_KEY_COUNT 12

// Touch thresholds/defaults (per-key calibration happens in keys module)
#define TOUCH_THRESHOLD_DEFAULT 30

// PWM channels for audio output and VCA LED
#define pdm_channel 0
#define pdm_freq 100000
#define pdm_res 8
#define led_channel 1
#define led_freq 500
#define led_res 8

// Audio write wrapper (implemented in src/hal.cpp)
void audioWrite(uint8_t v);
// Initialize HAL pins used by input subsystem
void hal_initPins();

#endif
