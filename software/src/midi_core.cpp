#include <Arduino.h>
#include "midi_core.h"
#include "globals.h"
#if defined(ARDUINO_ARCH_ESP32)
#include "class/midi/midi_device.h"
#endif

// Lightweight MIDI core parser. Emits high-level events via weak
// handlers that can be overridden by synth-specific code.

static uint8_t s_channel = 0; // 0 == listen to all channels
static uint8_t s_runningStatus = 0;
static uint8_t s_dataCount = 0;
static uint8_t s_dataByte1 = 0;

void midiSetChannel(uint8_t ch){
  if (ch == 0) s_channel = 0;
  else s_channel = (ch - 1) & 0x0F;
}

void midiBegin(){
  s_runningStatus = 0;
  s_dataCount = 0;
#if defined(ARDUINO_ARCH_ESP32)
  Serial1.begin(31250);
#else
  Serial.begin(31250);
#endif
}

static Stream *midiStream(){
#if defined(ARDUINO_ARCH_ESP32)
  return &Serial1;
#else
  return &Serial;
#endif
}

// Weak event handlers - synth should provide non-weak implementations.
void onNoteOn(uint8_t channel, uint8_t note, uint8_t vel) __attribute__((weak));
void onNoteOff(uint8_t channel, uint8_t note, uint8_t vel) __attribute__((weak));
void onControlChange(uint8_t channel, uint8_t cc, uint8_t val) __attribute__((weak));
void onProgramChange(uint8_t channel, uint8_t program) __attribute__((weak));
void onPitchBend(uint8_t channel, int bend) __attribute__((weak));
// System realtime / clock handlers
void onMidiClock() __attribute__((weak));
void onMidiStart() __attribute__((weak));
void onMidiContinue() __attribute__((weak));
void onMidiStop() __attribute__((weak));

void onNoteOn(uint8_t channel, uint8_t note, uint8_t vel) {}
void onNoteOff(uint8_t channel, uint8_t note, uint8_t vel) {}
void onControlChange(uint8_t channel, uint8_t cc, uint8_t val) {}
void onProgramChange(uint8_t channel, uint8_t program) {}
void onPitchBend(uint8_t channel, int bend) {}
void onMidiClock() {}
void onMidiStart() {}
void onMidiContinue() {}
void onMidiStop() {}

// Helper: process a single raw MIDI byte through the parser state
static void processMidiByte(uint8_t b){
  // System realtime messages (0xF8..0xFF) are single-byte and do not affect running status
  if (b >= 0xF8){
    switch (b){
      case 0xF8: onMidiClock(); break; // MIDI Timing Clock
      case 0xFA: onMidiStart(); break; // Start
      case 0xFB: onMidiContinue(); break; // Continue
      case 0xFC: onMidiStop(); break; // Stop
      default: break;
    }
    return;
  }

  if (b & 0x80){
    s_runningStatus = b;
    s_dataCount = 0;
    return;
  }

  if (s_runningStatus == 0) return;

  uint8_t status = s_runningStatus & 0xF0;
  uint8_t channel = s_runningStatus & 0x0F;

  if (status == 0x90){
    if (s_dataCount == 0){ s_dataByte1 = b; s_dataCount = 1; }
    else if (s_dataCount == 1){ if (s_channel == 0 || channel == s_channel) onNoteOn(channel, s_dataByte1, b); s_dataCount = 0; }
  }
  else if (status == 0x80){
    if (s_dataCount == 0){ s_dataByte1 = b; s_dataCount = 1; }
    else if (s_dataCount == 1){ if (s_channel == 0 || channel == s_channel) onNoteOff(channel, s_dataByte1, b); s_dataCount = 0; }
  }
  else if (status == 0xB0){
    if (s_dataCount == 0){ s_dataByte1 = b; s_dataCount = 1; }
    else { uint8_t cc = s_dataByte1; uint8_t val = b; if (s_channel == 0 || channel == s_channel) onControlChange(channel, cc, val); s_dataCount = 0; }
  }
  else if (status == 0xC0){
    if (s_channel == 0 || channel == s_channel) onProgramChange(channel, b); s_dataCount = 0;
  }
  else if ((status & 0xF0) == 0xE0){
    if (s_dataCount == 0){ s_dataByte1 = b; s_dataCount = 1; }
    else { int bend = (int(s_dataByte1) | (int(b) << 7)) - 8192; if (s_channel == 0 || channel == s_channel) onPitchBend(channel, bend); s_dataCount = 0; }
  }
  else {
    s_dataCount = 0;
  }
}

void midiLoop(){
#if defined(ARDUINO_ARCH_ESP32)
  // Prefer USB MIDI (TinyUSB) if mounted and has data
  if (tud_midi_mounted() && tud_midi_available() > 0){
    uint8_t buf[64];
    uint32_t n = tud_midi_stream_read(buf, sizeof(buf));
    for (uint32_t i=0;i<n;i++) processMidiByte(buf[i]);
  }
#endif

  // Fallback to serial MIDI transport
  Stream *s = midiStream();
  while (s->available()){
    int v = s->read();
    if (v < 0) break;
    processMidiByte((uint8_t)v);
  }
}
