#ifndef MIDI_CORE_H
#define MIDI_CORE_H

#include <Arduino.h>

// MIDI core API: parser and channel control
void midiBegin();
void midiLoop();
void midiSetChannel(uint8_t ch);

// Event handler signatures (implement in synth code to receive events)
void onNoteOn(uint8_t channel, uint8_t note, uint8_t vel);
void onNoteOff(uint8_t channel, uint8_t note, uint8_t vel);
void onControlChange(uint8_t channel, uint8_t cc, uint8_t val);
void onProgramChange(uint8_t channel, uint8_t program);
void onPitchBend(uint8_t channel, int bend);

#endif
