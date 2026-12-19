#ifndef AUDIO_H
#define AUDIO_H

#include <Arduino.h>

// Initialize audio timer at given sample rate (Hz)
void setupAudioTimer(uint32_t sampleRate);

// This function is implemented in Nebular.ino and contains the original ISR body.
// It must be placed in IRAM for ISR safety.
extern "C" void IRAM_ATTR audioISRBody();

// Convenience to stop the audio timer
void stopAudioTimer();

#endif
