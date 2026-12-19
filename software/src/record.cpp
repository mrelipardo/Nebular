#include <Arduino.h>
#include "globals.h"

// Record module: isolate logic for maintainability while preserving
// existing global variables and runtime behavior used elsewhere.

static const int RECORD_BANK_SIZE = 32;
static const int REST_MARKER = 63;
static const unsigned long RECORD_SAMPLE_DELAY_MS = 10;

// Handle edge and state for the record button (rcount -> record)
static void handleRecordButton() {
  if (recordbutton != prevrecordbutton) {
    if (recordbutton == HIGH) {
      rcount++;
      rplace = 0;
    }
    prevrecordbutton = recordbutton;
    prevrcount = rcount;
  }

  // Normalize rcount into explicit record states (0 = off, 1 = on)
  if (rcount <= 0) {
    rcount = 0;
    record = 0;
  } else if (rcount == 1) {
    record = 1;
  } else {
    // Any count > 1 wraps back to 0 (preserve original behaviour)
    rcount = 0;
    record = 0;
  }
}

// Handle rest button edge: write a rest marker into the bank
static void handleRestButton() {
  if (restbutton != prevrestbutton) {
    if (restbutton == HIGH) {
      if (rplace < RECORD_BANK_SIZE) {
        recordbank[rplace] = REST_MARKER;
        rplace++;
        rstop = rplace;
        digitalWrite(VCA_LED_PIN, HIGH);
      }
      rest = 1;
    } else {
      rest = 0;
    }
    prevrestbutton = restbutton;
  } else {
    rest = 0;
  }
}

// Ensure record bank bounds are respected
static void enforceBankLimits() {
  if (rplace >= RECORD_BANK_SIZE) {
    digitalWrite(VCA_LED_PIN, LOW);
    record = 0;
    rplace = 0;
  }
}

// When active recording, sample key events and write them into the bank
static void processActiveRecording() {
  if (record != 1) return;

  digitalWrite(VCA_LED_PIN, HIGH);
  if (rplace >= RECORD_BANK_SIZE) return;

  delay(RECORD_SAMPLE_DELAY_MS); // preserve original timing behaviour

  if (kh != prevkh2 || keypress != prevkeypress2) {
    if (keydown == 1) {
      recordbank[rplace] = key;
      rplace++;
      rstop = rplace;
    }
    prevkh2 = kh;
    prevkeypress2 = keypress;
  }
}

void RECORD() {
  handleRecordButton();
  handleRestButton();
  enforceBankLimits();
  processActiveRecording();
  prevrecord = record;
}
