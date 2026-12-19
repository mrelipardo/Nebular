#include <Arduino.h>
#include "globals.h"

void WAVESELECT(){
  
  ////////////////////////////////////////////////////////////////// Wave select /////////////////////////////////////////////////////
  // Just like the LFO pot except the variable inside each mode controls release.
  if (attackmode != prevattackmode || wavepot != prevwavepot){
    cprev2 = 0;
    attacka = 0;
    attackw = 0;
  }

  // Handle attack mode state machine
  if (attackmode == 0){
    frequencyouta = frequencyout;
  } else if (attackmode == 2){
    // gate: toggle frequencyouta between 0 and frequencyout based on counta
    attacka = 0;
    if (millis() - cprev2 > attacklength) {
      cprev2 = millis();
      counta++;
    }
    if (counta == 0){
      frequencyouta = frequencyout;
      toplatcha = 0;
    } else if (counta == 1){
      frequencyouta = 0;
      toplatcha = 0;
    } else if (counta >= 2){
      counta = 0;
    }
  } else if (attackmode == 3){
    // wiggle: add/subtract attackw from frequencyout
    frequencyouta = frequencyout + attackw;
    if (attackw >= frequencyc / 12) upa = 0;
    if (attackw <= (frequencyc / -12)) upa = 1;
    if (millis() - cprev2 > attacklength){
      cprev2 = millis();
      if (upa == 1) attackw += (frequencyc / 24);
      else attackw -= (frequencyc / 24);
    }
  } else if (attackmode == 4){
    // triangle modulation on tria
    frequencyouta = frequencyout;
    if (tria >= 255) upa = 0;
    if (tria <= 0)   upa = 1;
    if (millis() - cprev2 > attacklength){
      cprev2 = millis();
      if (upa == 1) tria += 4;
      else tria -= 4;
    }
  }

  // Map wavepot positions to presets (centralized switch for readability)
  switch (wavepot){
    case 0:
      releaselength = 5;
      waveselect = 0; subwaveselect = 32; oscsel = 2; attackmode = 0;
      break;
    case 1:
      releaselength = 40;
      waveselect = 0; subwaveselect = 32; oscsel = 2; attackmode = 0;
      break;
    case 2:
      releaselength = 5;
      waveselect = 319; subwaveselect = 319; oscsel = 4; attackmode = 0;
      break;
    case 3:
      releaselength = 40;
      waveselect = 319; subwaveselect = 319; oscsel = 4; attackmode = 0;
      break;
    case 4:
      attacklength = 6; releaselength = 30;
      waveselect = 64; oscsel = 2; attackmode = 3;
      break;
    case 5:
      attacklength = 24; releaselength = 35;
      waveselect = 64; oscsel = 2; attackmode = 3;
      break;
    case 6:
      attacklength = 24; releaselength = 15;
      waveselect = 64; subwaveselect = 64; oscsel = 2; attackmode = 2;
      break;
    case 7:
      attacklength = 48; releaselength = 15;
      waveselect = 64; subwaveselect = 64; oscsel = 2; attackmode = 2;
      break;
    case 8:
      attacklength = 64; releaselength = 16;
      waveselect = 575; noise = 0; oscsel = 6; attackmode = 4;
      break;
    case 9:
      attacklength = 64; releaselength = 50;
      waveselect = 575; noise = 0; oscsel = 6; attackmode = 4;
      break;
    case 10:
      releaselength = 2; waveselect = 0; noise = 0; oscsel = 1; break;
    case 11:
      releaselength = 25; waveselect = 0; noise = 0; oscsel = 1; break;
    case 12:
      releaselength = 5; waveselect = 575; oscsel = 1; attackmode = 0; break;
    case 13:
      releaselength = 25; waveselect = 575; oscsel = 1; attackmode = 0; break;
    case 14:
      releaselength = 1; oscsel = 3; break;
    case 15:
      releaselength = 25; oscsel = 3; break;
    default:
      break;
  }

  prevwavepot = wavepot;
  prevattackmode = attackmode;
}