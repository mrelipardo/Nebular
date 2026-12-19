#include <Arduino.h>
#include "globals.h"

// Helper to set arpeggiator rates (linear map from arppot range)
static inline void set_arprates(int lo, int hi, int f_from, int f_to){
  arprateL = map(arppot, lo, hi, maxarp, 1);
  arprateL = constrain(arprateL, 1, maxarp);
  arprateF = map(arppot, lo, hi, f_from, f_to);
  arprateF = constrain(arprateF, 1, 4);
}

static void mode_reset(){
  remember[1] = key;
  count = 0;
}

static void mode_cell_a(){
  set_arprates(5,170,4,1);
  if (count==0){
    remember[0] = key; remember[1] = key + 0; toplatcha = 0;
  } else if (count==1){
    remember[0] = key; remember[1] = key + 2; toplatcha = 0;
  } else if (count>=2){ count = 0; }
}

static void mode_cell_b(){
  set_arprates(170,340,1,4);
  if (count==0){ remember[0] = key; remember[1] = key + 0; }
  else if (count==1){ remember[0] = key; remember[1] = key - 1; }
  else if (count==2){ remember[0] = key; remember[1] = key - 2; }
  else if (count>=3){ count = 0; }
}

static void mode_sequential_inc(){
  set_arprates(340,510,1,4);
  if (count < 8){ remember[0] = key; remember[1] = key + count; }
  else { count = 0; }
}

static void mode_sequential_dec(){
  set_arprates(510,680,1,4);
  if (count < 8){ remember[0] = key; remember[1] = key + 8 - count; }
  else { count = 0; }
}

static void mode_randomized(){
  recordlatch = 0; resta = 0; rest = 0;
  set_arprates(680,850,1,4);
  if (count==0){ remember[0] = key; remember[1] = key + rarp; }
  else if (count==1){ rarp = random(-8,12); remember[0] = key; remember[1] = key + 0; }
  else { count = 0; }
}

static void mode_record_bank(){
  recordlatch = 0; rplace = 0; rcount = 0; record = 0;
  set_arprates(850,1020,1,4);
  if (count < rstop){
    if (recordbank[count] == 63){
      resta = 1; remember[0] = key; remember[1] = key;
    } else {
      resta = 0; remember[0] = key; remember[1] = key + recordbank[count];
    }
  } else { count = 0; }
}

static void mode_record_latch(){
  recordlatch = 1;
  digitalWrite(VCA_LED_PIN, LOW);
  resta = 0;
}

void ARP(){
  if (arppot < 5){ mode_reset(); }
  else if (arppot < 170){ mode_cell_a(); }
  else if (arppot < 340){ mode_cell_b(); }
  else if (arppot < 510){ mode_sequential_inc(); }
  else if (arppot < 680){ mode_sequential_dec(); }
  else if (arppot < 850){ mode_randomized(); }
  else if (arppot < 1020){ mode_record_bank(); }
  else { mode_record_latch(); }

  if (prevarprateF != arprateF) previrtempo = 0;
  prevarprateF = arprateF;
}
