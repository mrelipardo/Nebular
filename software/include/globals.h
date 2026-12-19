#ifndef GLOBALS_H
#define GLOBALS_H

#include <Arduino.h>
#include "hal.h"
#include "vactrol.h"

// Core state variables (declared in src/main.cpp)
extern int i1, i2, i3, i4, tria;
extern uint8_t b1, b2, b3, b4;
extern int epot, dswitch, noisekey, rarp;
extern long fpot, bpot, gpot, recordinput;
extern long thecount;

extern volatile unsigned long accumulator;
extern volatile unsigned long accumulator2;
extern volatile unsigned long accumulator3;
extern volatile unsigned long accumulator4;
extern volatile unsigned long accumulator5;
extern volatile unsigned long increment;
extern volatile unsigned long increment2;
extern volatile unsigned long increment3;
extern volatile unsigned long increment4;
extern volatile unsigned long increment5;
extern volatile unsigned long increment6;
extern volatile unsigned long increment7;

// Polyphony configuration: number of simultaneous voices (1..5)
#define MAX_POLY_VOICES 5
extern int polyphony;

// MIDI CC -> pot mapping config (can be remapped at runtime)
extern int midiCC_lfo;   // CC number mapped to `lfopot`
extern int midiCC_arp;   // CC number mapped to `arppot`
extern int midiCC_wave;  // CC number mapped to `wavepot`
extern int midiCC_polyphony; // CC number mapped to `polyphony`

// Pot sampling configuration (ms) and hysteresis threshold (units match existing pot scale)
extern int pot_sample_ms;      // milliseconds between pot samples
extern uint8_t pot_hysteresis; // minimum delta to accept as change

// Additional shared runtime state
extern int j;
extern int keypressb;
extern int keypressd;
extern int key;
extern int prevkh;
extern int prevkeydown;
extern int releaseb;
extern long prev;
extern byte scan;
// Additional control and mode flags
extern int shiftbutton;
extern int irswitch;
extern int restbutton;
extern int prevrestbutton;

// Wave / oscillator controls
extern int frequencyouta;
extern int subwaveselect;
extern int oscsel;
extern int noise;
extern int tunemode;

// LFO helpers
extern int r2;
extern unsigned int lfsr2;

// Common synth state used by extracted modules
extern int oscswitch;
extern int waveselect;
extern int release;
extern int releaselength;
extern int waveoff;
extern int uosc;
extern int osc;

// ARP/LFO/GLIDE/RECORD/WAVESELECT variables (declared in main.cpp)
extern int arppot, count, toplatcha, maxarp;
extern int arprateL, arprateF, prevarprateF, previrtempo;
extern int recordlatch, resta, rest, rcount, rplace, rstop;
extern int record, prevrecord, prevrecordbutton, recordbutton, prevrcount;
extern int recordbank[];
extern int remember[];

extern int lfopot, lforate, lforateC, prev4, lfo, up;
extern int maxbrightness;

extern int glidebutton, prevglidebutton, glide;
extern int keyr1, keyr0, keyoffset, offsetpot, keypotm, temperment;
extern int shiftcount;
extern int tempermentbutton;
extern byte prevshiftbutton;
extern int shift;
extern int offx;
extern int frequencyc, frequencyp, frequencyout, gliderate;
extern int frequency_delta, glide_offset, glide_step, prev9;
extern int scale[];
extern unsigned long chromatic[];

extern int attackmode, prevattackmode, prevwavepot, wavepot;
extern unsigned long cprev2;
extern int attacka, attackw, attacklength, counta, toplatcha;
extern int upa;

// IR / other shared variables
extern int irin, previrin, irtempo, ir, arprate, prev8;

// Touch/keys related (used by record)
extern int kh, prevkh2, prevkeypress2, keypress, prevkeypress, keydown;

// LFSR / randomness used across modules
extern unsigned int lfsr;
extern unsigned int icnt1;
extern int bitholder;

// Droney mode controls (oscswitch==2)
extern byte dronemode;
extern byte dronemodebutton;
extern byte prevdronemodebutton;

// Vactrol emulator (global instance declared in src/globals.cpp)
extern Vactrol vactrol;

#endif
