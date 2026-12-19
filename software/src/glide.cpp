#include <Arduino.h>
#include "globals.h"

void GLIDE(){
  /////////////////////////////////////////////////////////////////////////////////// glide

  if (glidebutton != prevglidebutton){
    if (glidebutton == HIGH) {
      glide++;
        analogWrite(VCA_LED_PIN, 255);
    }     

    else{

    }
    prevglidebutton = glidebutton;
  }

  // Compute key indices based on temperament
  switch (temperment) {
    case 1:
      keyr1 = scale[remember[1] + 5] + keyoffset + offsetpot + keypotm;
      keyr0 = scale[remember[0] + 5] + keyoffset + offsetpot + keypotm;
      break;
    case 2:
      keyr1 = scale[remember[1] + 3] + keyoffset + offsetpot + keypotm;
      keyr0 = scale[remember[0] + 3] + keyoffset + offsetpot + keypotm;
      break;
    default:
      keyr1 = remember[1] + keyoffset + 12 + offsetpot + keypotm;
      keyr0 = remember[0] + keyoffset + 12 + offsetpot + keypotm;
      break;
  }

  frequencyc = chromatic[keyr1];
  frequencyp = chromatic[keyr0];

  // Map glide mode to a glide rate (ms)
  const int GLIDE_RATES[] = {0, 2, 6, 12};
  const int GLIDE_MODES = sizeof(GLIDE_RATES) / sizeof(GLIDE_RATES[0]);
  if (glide >= GLIDE_MODES) {
    glide = 0;
  }
  gliderate = GLIDE_RATES[glide];

  // Update glide transition
  if (gliderate > 0) {
    frequencyout = frequencyp + glide_offset;
    frequency_delta = frequencyc - frequencyp;
    glide_step = (frequency_delta / 16);

    if (millis() - prev9 > gliderate) {
      prev9 = millis();
      glide_offset += glide_step;
    }

    if ((frequency_delta > 0 && glide_offset >= frequency_delta) || (frequency_delta < 0 && glide_offset <= frequency_delta) || (frequency_delta == 0)) {
      remember[0] = remember[1];
      glide_offset = 0;
    }
  } else {
    frequencyout = frequencyc;
  }
}
