#include "globals.h"

// Core state variables
int i1, i2, i3, i4, tria=0;
uint8_t b1=0, b2=0, b3=0, b4=0;
int epot=0, dswitch=0, noisekey=0, rarp=0;
long fpot=0, bpot=0, gpot=0, recordinput=0;
long thecount=0;

volatile unsigned long accumulator = 0;
volatile unsigned long accumulator2 = 0;
volatile unsigned long accumulator3 = 0;
volatile unsigned long accumulator4 = 0;
volatile unsigned long accumulator5 = 0;
volatile unsigned long increment = 0;
volatile unsigned long increment2 = 0;

// Polyphony defaults to mono (changeable at runtime)
int polyphony = 1;
// Default MIDI CC assignments (can be remapped at runtime)
int midiCC_lfo = 1;   // maps CC 1 -> `lfopot` by default
int midiCC_arp = 2;   // maps CC 2 -> `arppot` by default
int midiCC_wave = 3;  // maps CC 3 -> `wavepot` by default
int midiCC_polyphony = 23; // maps CC 23 -> `polyphony` by default
volatile unsigned long increment3 = 0;
volatile unsigned long increment4 = 0;
volatile unsigned long increment5 = 0;
volatile unsigned long increment6 = 0;
volatile unsigned long increment7 = 0;

// Pot sampling defaults: sample every 20 ms, hysteresis threshold = 2
int pot_sample_ms = 20;
uint8_t pot_hysteresis = 2;

// Common synth state
int oscswitch = 1;
int waveselect = 0;
int release = 255;
int releaselength = 10;
int waveoff = 0;
int uosc = 0;
int osc = 0;

// ARP/LFO/GLIDE/RECORD/WAVESELECT state
int arppot = 0;
int count = 0;
int toplatcha = 0;
int maxarp = 16;
int arprateL = 1;
int arprateF = 1;
int prevarprateF = 0;
int previrtempo = 0;

int recordlatch = 0;
int resta = 0;
int rest = 0;
int rcount = 0;
int rplace = 0;
int rstop = 0;

int record = 0;
int prevrecord = 0;
int prevrecordbutton = 0;
int recordbutton = 0;
int prevrcount = 0;
int recordbank[32] = {0};
int remember[2] = {0,0};

int lfopot = 0;
int lforate = 0;
int lforateC = 0;
int prev4 = 0;
int lfo = 0;
int up = 0;
int maxbrightness = 64;

int glidebutton = 0;
int prevglidebutton = 0;
int glide = 0;
int glide_offset = 0;
int glide_step;
int frequency_delta = 0;
int keyr1 = 0, keyr0 = 0, keyoffset = 0, offsetpot = 0, keypotm = 0, temperment = 0;
int frequencyc = 0, frequencyp = 0, frequencyout = 0, gliderate = 0;
int prev9 = 0;

// scale and chromatic tables (copied from legacy sketch for compatibility)
int scale[] = {
  0, 2, 4, 5, 7, 9, 11, 12, 14, 16, 17, 19, 21, 23, 24, 26, 28, 29, 31, 33, 35, 36, 38, 40, 41, 43, 45, 47, 48, 50, 52, 53, 55, 57, 59, 60, 62, 64
};
unsigned long chromatic[] = {
  2750, 2914, 3087, 3270, 3465, 3671, 3889, 4120, 4365, 4625, 4900, 5191, 5500, 5827, 6174, 6541, 6930, 7342, 7778,
  8241, 8731, 9250, 9800, 10383, 11000, 11654, 12347, 13081, 13859, 14683, 15556, 16481, 17461, 18500, 19600,
  20765, 22000, 23308, 24694, 26163, 27718, 29367, 31113, 32963, 34923, 36999, 39200, 41531, 44000, 46616, 49388,
  52325, 55437, 58733, 62225, 65926, 69846, 73999, 78399, 83061, 88000, 93233, 98777, 104650, 110873, 117466,
  124451, 131851, 139691, 147998, 156798, 166122, 176000, 186466, 197553, 209300, 221746, 234932, 248902, 263702,
  279383, 295996, 313596, 332244, 352000, 372931, 395107, 418601
};

int attackmode = 0, prevattackmode = 0, prevwavepot = 0, wavepot = 0;
unsigned long cprev2 = 0;
int attacka = 0, attackw = 0, attacklength = 0, counta = 0;
int upa = 0;

// additional wave / control variables
int frequencyouta = 0;
int subwaveselect = 0;
int oscsel = 0;
int noise = 0;
int tunemode = 0;

// control pins / buttons
int shiftbutton = 0;
int irswitch = 0;
int restbutton = 0;
int prevrestbutton = 0;

// LFO helper values
int r2 = 0;
unsigned int lfsr2 = 0xBEEF;

// IR / timing
int irin = 0;
int previrin = 0;
int irtempo = 0;
int ir = 0;
int arprate = 10;
int prev8 = 0;

// Key/touch state
int kh = 0;
int prevkh2 = 0;
int prevkeypress2 = 0;
int keypress = 0;
int prevkeypress = 0;
int keydown = 0;

// Keys module expected symbols
int j = 0;
int keypressb = 0;
int keypressd = 0;
int key_prev_unused = 0; // placeholder
int key = 1;
int prevkh = 1;
int prevkeydown = 0;
int releaseb = 0;
long prev = 0;
byte scan = 1;

// SHIFT/temperment state (from legacy)
byte prevshiftbutton = 0;
int shift = 0;
int offx = 0;
int shiftcount = 0;
int tempermentbutton = 0;

// LFSR / randomness used in main loop
unsigned int lfsr = 0xACE1u;
unsigned int icnt1 = 0;
int bitholder = 0;

// Droney mode
byte dronemode = 3;
byte dronemodebutton = 0;
byte prevdronemodebutton = 0;

// Vactrol instance (default parameters will be initialized in setup())
Vactrol vactrol;
