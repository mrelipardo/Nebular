#include <Arduino.h>
#include "hal.h"
#include "wave.h"
#include "keys.h"
#include "audio.h"
#include "globals.h"
#include "dds.h"
#include "arp.h"
#include "lfo.h"
#include "glide.h"
#include "shift.h"
#include "record.h"
#include "waveselect.h"
#include "midi_core.h"
#include "midi_synth.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "control_manager.h"

#if defined(ARDUINO_ARCH_ESP32)
#include "tusb.h"
#endif

void setup(){
  // Basic pin configuration (use centralized HAL definitions)
  hal_initPins();

  // initialize modules
  keysBegin();
  midiBegin();
  control_init();

  // determine oscillator mode
  if (digitalRead(SHIFT_BUTTON_PIN) == LOW) oscswitch = 2;
  else oscswitch = 1;

  // audio timer and key strobe
  pinMode(KEY_STROBE_PIN, OUTPUT);
  digitalWrite(KEY_STROBE_PIN, LOW);
  pinMode(AUDIO_DAC_PIN, OUTPUT);
  setupAudioTimer(31250);

  // Create MIDI/background task on core 0 (USB, Serial MIDI, UI)
  xTaskCreatePinnedToCore(
    [](void*){ // midiTask
      for(;;){
#if defined(ARDUINO_ARCH_ESP32)
        tud_task();
#endif
        midiLoop();
        vTaskDelay(pdMS_TO_TICKS(1));
      }
    },
    "MIDI", 4096, NULL, 1, NULL, 0);

  // Create audio/low-latency task on core 1 (keys, LFO, DSP modules)
  xTaskCreatePinnedToCore(
    [](void*){ // audioTask
      // initialize vactrol for audio-rate smoothing
      vactrol.begin(31250.0f, 0.01f, 0.15f, 1.5f); // sample rate, attack time, release time, max gain
      for(;;){
        // Abstracted control handling: drain queue, sample ADCs, smoothing, hysteresis
        CONTROL();
        KEYS();

        LFO();
        ARP();
        WAVESELECT();
        GLIDE();
        SHIFT();
        DDS();
        // update vactrol target from LFO LED target (mirror) so software vactrol follows UI
        // normalize lfo target (lfo is 0..maxbrightness)
        {
          float lfoval = (float)lfo / (float)maxbrightness;
          vactrol.setTarget(constrain(lfoval, 0.0f, 1.0f));
          // advance a small number of audio samples per task loop to keep state moving
          // (audioISRBody does per-sample processing; here we nudge state for safety)
          vactrol.process();
        }
        RECORD();

        vTaskDelay(pdMS_TO_TICKS(1));
      }
    },
    "AUDIO", 4096, NULL, 24, NULL, 1);
}
void loop(){
  // main loop idle - work is handled in pinned FreeRTOS tasks
  vTaskDelay(pdMS_TO_TICKS(1000));
}



