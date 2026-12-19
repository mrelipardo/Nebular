#include <Arduino.h>
#include <math.h>
#include "midi_core.h"
#include "midi_synth.h"
#include "globals.h"
#include "control_manager.h"

// Synth-specific MIDI handlers and helpers.

static int s_lastNote = -1;
static uint8_t s_lastVelocity = 0;
static bool s_noteOn = false;

// Voice allocation table and helpers
static int s_voiceNote[MAX_POLY_VOICES];

static int findFreeVoice(){
  for (int i=0;i<polyphony && i<MAX_POLY_VOICES;i++){
    if (s_voiceNote[i] < 0) return i;
  }
  return -1;
}

static int findVoiceByNote(int note){
  for (int i=0;i<polyphony && i<MAX_POLY_VOICES;i++){
    if (s_voiceNote[i] == note) return i;
  }
  return -1;
}

static void setVoiceIncrement(int slot, unsigned long mapped){
  switch(slot){
    case 0: increment = mapped; break;
    case 1: increment2 = mapped; break;
    case 2: increment3 = mapped; break;
    case 3: increment4 = mapped; break;
    case 4: increment5 = mapped; break;
    default: break;
  }
}

static void clearVoice(int slot){
  switch(slot){
    case 0: increment = 0; break;
    case 1: increment2 = 0; break;
    case 2: increment3 = 0; break;
    case 3: increment4 = 0; break;
    case 4: increment5 = 0; break;
    default: break;
  }
}

// Event handlers (override weak defaults in midi_core)
void onNoteOn(uint8_t channel, uint8_t note, uint8_t vel){
  s_lastNote = note;
  s_lastVelocity = vel;
  s_noteOn = (vel > 0);

  // compute frequency in the same units used elsewhere (Hz * 100)
  double hz = 440.0 * pow(2.0, ((int)note - 69) / 12.0);
  unsigned long mapped = (unsigned long)(hz * 100.0 + 0.5);

  // allocate a voice
  int slot = findFreeVoice();
  if (slot >= 0 && slot < MAX_POLY_VOICES && slot < polyphony){
    s_voiceNote[slot] = note;
    setVoiceIncrement(slot, mapped);
  } else {
    // no free voice: steal the last voice (simple policy)
    int steal = 0;
    if (polyphony > 1) steal = (polyphony - 1) % MAX_POLY_VOICES;
    s_voiceNote[steal] = note;
    setVoiceIncrement(steal, mapped);
  }

  // update shared state to emulate a key press
  keypress = 1;
  keypressb = 1;
  keypressd = 1;
  keydown = 1;
  kh = (note % 12) + 1;
  remember[0] = prevkh;
  remember[1] = kh;
  release = 255;
  releaseb = 255;
}

void onNoteOff(uint8_t channel, uint8_t note, uint8_t vel){
  int slot = findVoiceByNote(note);
  if (slot >= 0){
    clearVoice(slot);
    s_voiceNote[slot] = -1;
  }
  // if the released note matched last note, clear key flags
  if (s_lastNote == note){
    s_noteOn = false;
    keypressb = 0;
    keypressd = 0;
    keypress = 0;
    keydown = 0;
  }
}



void onControlChange(uint8_t channel, uint8_t cc, uint8_t val){
  ControlMsg m;
  m.type = CTRL_SET;
  m.timestamp = millis();
  // Map configured CCs to control manager messages
  if (cc == midiCC_lfo){
    m.controlId = CONTROL_LFO;
    m.value = map(val, 0, 127, 0, 1023);
    control_send(&m, 0);
  } else if (cc == midiCC_arp){
    m.controlId = CONTROL_ARP;
    m.value = map(val, 0, 127, 0, 1023);
    control_send(&m, 0);
  } else if (cc == midiCC_wave){
    m.controlId = CONTROL_WAVE;
    m.value = map(val, 0, 127, 0, 15);
    control_send(&m, 0);
  } else if (cc == midiCC_polyphony){
    m.controlId = CONTROL_POLYPHONY;
    m.value = map(val, 0, 127, 1, MAX_POLY_VOICES);
    control_send(&m, 0);
  }
}

// Accessors
int midiGetNote(){ return s_lastNote; }
uint8_t midiGetVelocity(){ return s_lastVelocity; }
bool midiIsNoteOn(){ return s_noteOn; }

// Initialize voice table at startup; keep it idempotent
__attribute__((constructor)) static void init_voice_table(){
  for (int i=0;i<MAX_POLY_VOICES;i++) s_voiceNote[i] = -1;
}

// MIDI clock -> arpeggiator sync implementation
// We'll use 24 MIDI clocks == one quarter note. Measure time between 24-clock intervals.
static uint32_t s_lastClockMicros = 0;
static int s_clockCount = 0;

void onMidiStart(){
  s_lastClockMicros = micros();
  s_clockCount = 0;
  previrtempo = millis();
}

void onMidiStop(){
  // stop: reset counters
  s_lastClockMicros = 0;
  s_clockCount = 0;
}

void onMidiClock(){
  // count clocks; when we reach 24, compute ms per quarter note and update arprate
  if (s_lastClockMicros == 0) s_lastClockMicros = micros();
  s_clockCount++;
  if (s_clockCount >= 24){
    uint32_t now = micros();
    uint32_t delta_us = now - s_lastClockMicros;
    s_lastClockMicros = now;
    s_clockCount = 0;

    uint32_t irtempo_ms = delta_us / 1000; // ms per quarter note
    if (arprateF <= 0) arprateF = 1;
    arprate = (int)(irtempo_ms / (uint32_t)arprateF);
    previrtempo = millis();
    ir = 1;
  }
}
