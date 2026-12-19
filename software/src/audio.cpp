#include "audio.h"
#include "hal.h"
#include "globals.h"
#include "wave.h"
#include "vactrol.h"
#include <driver/timer.h>

static hw_timer_t * timer = NULL;

// ESP32 hardware timer callback; call the audio ISR body defined in the sketch.
void IRAM_ATTR onTimer(){
  // call into sketch-provided ISR body
  audioISRBody();
}

void setupAudioTimer(uint32_t sampleRate){
  if (timer) return;
  // use Arduino hw_timer API
  timer = timerBegin(0, 80, true); // prescaler 80 -> 1 microsecond ticks (assuming 80MHz)
  // alarm value in microseconds
  uint64_t alarm_us = 1000000ULL / sampleRate;
  timerAttachInterrupt(timer, &onTimer, true);
  timerAlarmWrite(timer, alarm_us, true);
  timerAlarmEnable(timer);
}

void stopAudioTimer(){
  if (!timer) return;
  timerAlarmDisable(timer);
  timerDetachInterrupt(timer);
  timerEnd(timer);
  timer = NULL;
}

// Minimal audio ISR body called from ESP32 hardware timer (IRAM safe)
// Mixes up to `polyphony` voices using the existing accumulator/increment slots.
void IRAM_ATTR audioISRBody(){
  // If in drone mode (oscswitch == 2) emulate legacy drone engine behavior
  if (oscswitch == 2){
    int uosc_local = 0;

    if (dronemode == 0){
      releaselength = 40;
      accumulator += (increment >> 1);
      uint8_t index = (accumulator >> 24);

      accumulator2 += (increment2 >> 2);
      uint8_t index2 = (accumulator2 >> 24);

      accumulator3 += bpot;
      uint16_t index3 = (accumulator3) >> 8;

      if (dswitch == 1){
        uosc_local = ((int)pgm_read_byte(&waveTable[index3 + waveoff])) - (((int)pgm_read_byte(&waveTable[index + waveoff]) * release) >> 8);
      } else {
        uosc_local = ((int)pgm_read_byte(&waveTable[index3 + waveoff])) ^ (((int)pgm_read_byte(&waveTable[index + waveoff]) * release) >> 8);
      }
    }
    else if (dronemode == 1){
      uosc_local = (osc * release) >> 8;
      releaselength = 40;

      accumulator5 += increment5;
      uint8_t index5 = (accumulator5 >> 24);

      accumulator += increment;
      uint8_t index = (accumulator >> 24);

      if (dswitch == 1){
        osc = (int)pgm_read_byte(&waveTable[index5 + waveselect]) - (int)pgm_read_byte(&waveTable[index + waveselect]);
      } else {
        osc = (((int)pgm_read_byte(&waveTable[index5 + waveselect])) * ((int)pgm_read_byte(&waveTable[index + waveselect]))) >> 8;
      }
    }
    else if (dronemode == 2){
      releaselength = 40;
      accumulator += (increment >> 1);
      uint8_t index = (accumulator >> 24);

      accumulator2 += (increment2 >> 2);
      uint8_t index2 = (accumulator2 >> 24);

      accumulator3 += bpot;

      b1++;
      b2 += 2;
      b3 += 3;
      b4 += epot;

      osc = (int)pgm_read_byte(&waveTable[waveoff + (index ^ b2 ^ b3)]) + (int)pgm_read_byte(&waveTable[waveoff + (index2 ^ b1 ^ b4)]);
      uosc_local = (osc * release) >> 8;
    }
    else if (dronemode == 3){
      // chaotic/droney mode
      accumulator += increment6;
      uint8_t index = (accumulator >> 24);

      accumulator2 += increment7;
      uint8_t index2 = (accumulator2 >> 24);

      if (icnt1++ == bpot){
        bitholder = ((lfsr >> 0) ^ (lfsr >> 2) ^ (lfsr >> 3) ^ (lfsr >> 5)) & 1;
        lfsr = (lfsr >> 1) | (bitholder << 15);
        icnt1 = 0;
      }

      if ((i2 += 4) > (lfsr * bitholder) + 1) i2 = 0;
      if ((i3 += 6) > (lfsr * 2 + 1)) i3 = 0;
      if ((i4 += 32) > ((lfsr * 16) + 1)) i4 = 0;

      if (dswitch == 1){
        if ((i2 += 4) > (lfsr * bitholder) + 1) i2 = 0;
        if ((i3 += 6) > (lfsr * 2 + 1)) i3 = 0;
        if ((i4 += 32) > ((lfsr * 16) + 1)) i4 = 0;
        uosc_local = (int)pgm_read_byte(&waveTable[waveoff + index]) - (int)pgm_read_byte(&waveTable[waveoff + index2]);
      } else {
        if ((i2 += 2) > (lfsr) + 1) i2 = 0;
        if ((i3 += 2) > (lfsr * 2 + 1)) i3 = 0;
        if ((i4 += 16) > ((lfsr * 2) + 1)) i4 = 0;
        uosc_local = (int)pgm_read_byte(&waveTable[waveoff + index]) - (int)pgm_read_byte(&waveTable[waveoff + index2]);
      }
    }

    if (dronemode >= 4) dronemode = 0;

    // apply vactrol gain per-sample (ISR-safe) and output as 8-bit value
    {
      float g = vactrol.processISR();
      int scaled = (int)((float)uosc_local * g + 0.5f);
      if (scaled < 0) scaled = 0;
      if (scaled > 255) scaled = 255;
      audioWrite((uint8_t)scaled);
    }
    return;
  }

  // Default polyphonic path (standard oscillator mode)
  uint32_t sum = 0;
  int voices = constrain(polyphony, 1, MAX_POLY_VOICES);

  for (int v = 0; v < voices; ++v){
    uint8_t sample = 0;
    switch(v){
      case 0:
        accumulator += increment;
        if (oscswitch == 1) sample = pgm_read_byte(&waveTable[(accumulator >> 24) + waveselect]);
        else sample = pgm_read_byte(&waveTable[(accumulator >> 24)]);
        break;
      case 1:
        accumulator2 += increment2;
        if (oscswitch == 1) sample = pgm_read_byte(&waveTable[(accumulator2 >> 24) + waveselect]);
        else sample = pgm_read_byte(&waveTable[(accumulator2 >> 24)]);
        break;
      case 2:
        accumulator3 += increment3;
        if (oscswitch == 1) sample = pgm_read_byte(&waveTable[(accumulator3 >> 24) + waveselect]);
        else sample = pgm_read_byte(&waveTable[(accumulator3 >> 24)]);
        break;
      case 3:
        accumulator4 += increment4;
        if (oscswitch == 1) sample = pgm_read_byte(&waveTable[(accumulator4 >> 24) + waveselect]);
        else sample = pgm_read_byte(&waveTable[(accumulator4 >> 24)]);
        break;
      case 4:
        accumulator5 += increment5;
        if (oscswitch == 1) sample = pgm_read_byte(&waveTable[(accumulator5 >> 24) + waveselect]);
        else sample = pgm_read_byte(&waveTable[(accumulator5 >> 24)]);
        break;
      default:
        sample = 0;
    }
    sum += sample;
  }

  // average the mixed samples and apply global release
  uint8_t avg = (uint8_t)(sum / voices);
  uint16_t out = (((uint16_t)avg) * ((uint16_t)release)) >> 8;
  // apply vactrol per-sample (ISR-safe)
  {
    float g = vactrol.processISR();
    int scaled = (int)((float)out * g + 0.5f);
    if (scaled < 0) scaled = 0;
    if (scaled > 255) scaled = 255;
    audioWrite((uint8_t)scaled);
  }
}
