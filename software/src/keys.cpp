#include <Arduino.h>
#include "keys.h"
#include "wave.h"
#include "hal.h"

// This module replaces the original KEYS() implementation and reads 12 touch keys

// External variables from Nebular.ino used/updated here
extern int j;
extern int kh;
extern int keypress;
extern int keypressb;
extern int keypressd;
extern int key;
extern int prevkh;
extern int prevkeypress;
extern int prevkeydown;
extern int keydown;
extern int remember[];
extern int release;
extern int releaseb;
extern int releaselength;
extern long prev;
extern byte scan;


static int baseline[TOUCH_KEY_COUNT];
static int threshold[TOUCH_KEY_COUNT];

void keysBegin(){
  // initialize HAL pins for keys
  hal_initPins();
  // sample baselines for touch pads
  for (int i=0;i<TOUCH_KEY_COUNT;i++){
    long sum = 0;
    for (int s=0;s<10;s++){
      sum += touchRead(KEY_TOUCH_PINS[i]);
      delay(5);
    }
    baseline[i] = sum/10;
    // threshold: touched values are lower; accept a safety margin
    threshold[i] = max(20, baseline[i] - TOUCH_THRESHOLD_DEFAULT);
  }
}

void KEYS(){
  // Replace the original AVR port-based scanning with touchRead + two digital inputs.
  j++;
  if (j>63) j=0;

  int detected = 0;
  int detectedIndex = 0; // 1-based

  // check touch pads first (0..TOUCH_KEY_COUNT-1 -> keys 1..10)
  for (int i=0;i<TOUCH_KEY_COUNT;i++){
    int v = touchRead(KEY_TOUCH_PINS[i]);
    if (v < threshold[i]){ // touched
      detected = 1;
      detectedIndex = i+1;
      break;
    }
  }

  if (detected){
    kh = detectedIndex;
    keypress = 1;
    keydown = 1;
    // keep compatibility flags (keypressb/keypressd) as simple mirror values
    keypressb = 1;
    keypressd = 1;
    // act like original: when key pressed set remember/ release
    remember[0] = prevkh;
    remember[1] = kh;
    release = 255;
    releaseb = 255;
    scan = 0;
  } else {
    keypressb = 0;
    keypressd = 0;
    // no key pressed
    keypress = 0;
    // handle release decay similar to original behaviour (lightweight)
    if (millis() - prev > releaselength ) {
      prev = millis();
      if (releaselength < 20){
        releaseb -= 4;
        if (release > 5){
          release -= (((release))*.3);
        }
        if (release <= 10){
          releaseb -= 4;
          release = 0;
        }
      } else {
        releaseb -= 4;
        if (release > 5){
          release -= (((release))*.02);
        }
        if (release <= 10){
          release = 0;
        }
      }
    }
    keydown = 0;
  }

  // update exposed state similar to original code
  key = kh;
  if (kh != prevkh || keypress != prevkeypress){
    if (keypress == 1){
      // reset count behaviour handled in original; keep minimal compatibility
      // (original set count=0 etc.)
    }
    prevkh = kh;
    prevkeypress = keypress;
    prevkeydown = keydown;
  }
}
