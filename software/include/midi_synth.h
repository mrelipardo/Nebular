#ifndef MIDI_SYNTH_H
#define MIDI_SYNTH_H

#include <Arduino.h>

// Synth-specific MIDI accessors
int midiGetNote();          // last received MIDI note (0-127)
uint8_t midiGetVelocity();  // last note velocity (0-127)
bool midiIsNoteOn();        // whether last note is on

// Optional: initialize synth MIDI state (called from setup)
void midiSynthInit();

#endif
