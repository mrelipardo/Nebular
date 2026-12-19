#include <Arduino.h>
#include "globals.h"

// LFO module refactor: split behavior into small helpers to improve readability.
static inline void set_vca_led(int value){
  analogWrite(VCA_LED_PIN, value);
}

static inline unsigned long now_ms(){ return millis(); }

static void mode_static_level(){
  lforate = map(lfopot, 0, 202, 0, maxbrightness);
  lforateC = constrain(lforate, 0, maxbrightness);
  set_vca_led(lforateC);
}

static void mode_ramp_cycle(){
  lforate = map(lfopot, 202, 404, 96, 1);
  lforateC = constrain(lforate, 1, 96);
  if (now_ms() - prev4 <= lforateC) return;
  prev4 = now_ms();
  lfo += 2;
  lfo += (lfo / 4);
  set_vca_led(lfo);
  if (lfo >= maxbrightness) lfo = 0;
}

static void mode_smooth_triangle(){
  lforate = map(lfopot, 404, 606, 64, 1);
  lforateC = constrain(lforate, 1, 64);
  if (lfo <= 5) up = 1;
  if (lfo >= maxbrightness) up = 0;
  if (now_ms() - prev4 <= lforateC) return;
  prev4 = now_ms();
  if (up == 1){
    lfo += 4;
    lfo += (lfo / 4);
  } else {
    lfo -= 4;
    lfo -= (lfo / 4);
  }
  set_vca_led(lfo);
}

static void mode_toggle_fast(){
  lforate = map(lfopot, 606, 808, 255, 1);
  lforateC = constrain(lforate, 1, 255);
  if (now_ms() - prev4 <= lforateC) return;
  prev4 = now_ms();
  if (lfo == 0){ set_vca_led(0); lfo = 1; }
  else { set_vca_led(maxbrightness); lfo = 0; }
}

static void mode_random(){
  lforate = map(lfopot, 808, 1010, 255, 1);
  lforateC = constrain(lforate, 1, 255);
  if (now_ms() - prev4 <= lforateC) return;
  prev4 = now_ms();
  r2 = (lfsr2 >> 8);
  set_vca_led(r2);
}

static void mode_toggle_arprate_div(int divisor){
  if (now_ms() - prev4 <= arprate / divisor) return;
  prev4 = now_ms();
  if (lfo == 0){ set_vca_led(0); lfo = 1; }
  else { set_vca_led(maxbrightness); lfo = 0; }
}

void LFO(){
  // Default brightness cap
  maxbrightness = 64;
  if (tunemode == 1) return;

  if (lfopot < 202) {
    mode_static_level();
  } else if (lfopot < 404) {
    mode_ramp_cycle();
  } else if (lfopot < 606) {
    mode_smooth_triangle();
  } else if (lfopot < 808) {
    mode_toggle_fast();
  } else if (lfopot < 1010) {
    mode_random();
  } else if (lfopot < 1020) {
    mode_toggle_arprate_div(3);
  } else {
    mode_toggle_arprate_div(2);
  }
}
