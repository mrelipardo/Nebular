#include "shift.h"
#include "globals.h"
#include <Arduino.h>

// Port of legacy SHIFT() behavior: long-press counts and temperment button handling.
void SHIFT(){
  if (shiftcount <= 600){
    if (shiftbutton != prevshiftbutton){
      if (shiftbutton == HIGH){
        shift++;
        shiftcount = 0;
      } else {
        shiftcount = 0;
      }
      prevshiftbutton = shiftbutton;
    }

    offx = 12;
    if (shift == 0) keyoffset = 0;
    if (shift > 3) shift = 0;
    if (shift > 0) keyoffset = (offx * shift);
  }

  if (shiftbutton == LOW){
    shiftcount++;
  }

  if (shiftcount > 600){
    analogWrite(VCA_LED_PIN, maxbrightness);
    digitalWrite(VCA_LED_PIN, LOW);
    tunemode = 1;
    if (shiftbutton != prevshiftbutton){
      if (shiftbutton == LOW){
        tunemode = 0;
        shiftcount = 0;
      }
    }
    prevshiftbutton = shiftbutton;
  }

  // temperment button handling was in CONTROLS() in legacy; read here when tunemode active
  if (tunemode == 1){
    tempermentbutton = digitalRead(TEMPERMENT_BUTTON_PIN);
    shiftbutton = digitalRead(SHIFT_BUTTON_PIN);
    // keypot handled elsewhere; keep behavior: map tempermentbutton -> temperment
    if (tempermentbutton != prevshiftbutton){
      // no-op: legacy toggles using the button; actual mapping happens in GLIDE()
    }
  }
}
