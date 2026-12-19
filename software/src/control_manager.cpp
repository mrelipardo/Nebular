#include "control_manager.h"
#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "globals.h"

static QueueHandle_t s_ctrlQueue = NULL;
// remote values supplied by web/MIDI (0..1023 by convention)
static int32_t s_remote[CONTROL_MAX];
// effective values currently used by engine (shadowed copy)
static int32_t s_effective[CONTROL_MAX];

void control_init(){
  if (s_ctrlQueue == NULL){
    s_ctrlQueue = xQueueCreate(32, sizeof(ControlMsg));
    if (!s_ctrlQueue) Serial.println("[ctrl] queue create failed");
  }
  for (int i=0;i<CONTROL_MAX;i++){ s_remote[i]=0; s_effective[i]=0; }
}

bool control_send(const ControlMsg *msg, uint32_t timeout_ms){
  if (!s_ctrlQueue) return false;
  TickType_t t = pdMS_TO_TICKS(timeout_ms);
  return xQueueSend(s_ctrlQueue, msg, t) == pdTRUE;
}

bool control_send_from_isr(const ControlMsg *msg){
  if (!s_ctrlQueue) return false;
  BaseType_t higher = pdFALSE;
  bool ok = xQueueSendFromISR(s_ctrlQueue, msg, &higher) == pdTRUE;
  if (higher) portYIELD_FROM_ISR();
  return ok;
}

void control_drain_apply(){
  if (!s_ctrlQueue) return;
  ControlMsg m;
  while (xQueueReceive(s_ctrlQueue, &m, 0) == pdTRUE){
    if (m.controlId < CONTROL_MAX){
      if (m.type == CTRL_SET){
        s_remote[m.controlId] = m.value;
        // Apply immediate to effective for controls that should update UI quickly
        s_effective[m.controlId] = m.value;
        // Mirror critical globals for backward compatibility where expected
        if (m.controlId == CONTROL_POLYPHONY){
          polyphony = constrain((int)m.value, 1, MAX_POLY_VOICES);
        } else if (m.controlId == CONTROL_WAVE){
          wavepot = (int)m.value & 0xFF;
        } else if (m.controlId == CONTROL_LFO){
          lfopot = (int)m.value;
        } else if (m.controlId == CONTROL_ARP){
          arppot = (int)m.value;
        }
      } else if (m.type == CTRL_REMAP_CC){
        // m.controlId holds target control id, m.value holds CC number
        if (m.controlId == CONTROL_LFO) midiCC_lfo = (int)m.value;
        if (m.controlId == CONTROL_ARP) midiCC_arp = (int)m.value;
        if (m.controlId == CONTROL_WAVE) midiCC_wave = (int)m.value;
        if (m.controlId == CONTROL_POLYPHONY) midiCC_polyphony = (int)m.value;
      }
    }
  }
}

void control_get_snapshot(int32_t out_remote[CONTROL_MAX], int32_t out_effective[CONTROL_MAX]){
  for (int i=0;i<CONTROL_MAX;i++){
    out_remote[i] = s_remote[i];
    out_effective[i] = s_effective[i];
  }
}

// Poll: drain queue then sample ADCs and apply smoothing/hysteresis.
// Intended to be called from the audio task (core 1).
void control_poll(){
  // first apply any incoming remote messages
  control_drain_apply();

  // Sampling and smoothing state (kept across calls)
  static uint16_t wavepot_smooth = 0;
  static uint16_t lfopot_smooth = 0;
  static uint16_t arppot_smooth = 0;
  static uint32_t last_pot_ms = 0;
  const uint16_t ALPHA_NUM = 51; // ~0.199 (51/256)
  const uint16_t ALPHA_DEN = 256;

  uint32_t now = millis();
  if ((int32_t)(now - last_pot_ms) < pot_sample_ms) return;
  last_pot_ms = now;

  if (oscswitch == 1){
    // raw ADC 12-bit values 0..4095 (use centralized POT_* macros)
    uint16_t raw_wave = analogRead(POT_WAVE_PIN);
    uint16_t raw_lfo  = analogRead(POT_LFO_PIN) >> 2; // scale to 0..1023
    uint16_t raw_arp  = analogRead(POT_ARP_PIN) >> 2; // scale to 0..1023

    // EMA smoothing (fixed-point)
    wavepot_smooth = (uint16_t)(((uint32_t)ALPHA_NUM * raw_wave + (uint32_t)(ALPHA_DEN - ALPHA_NUM) * wavepot_smooth) >> 8);
    lfopot_smooth  = (uint16_t)(((uint32_t)ALPHA_NUM * raw_lfo  + (uint32_t)(ALPHA_DEN - ALPHA_NUM) * lfopot_smooth)  >> 8);
    arppot_smooth  = (uint16_t)(((uint32_t)ALPHA_NUM * raw_arp  + (uint32_t)(ALPHA_DEN - ALPHA_NUM) * arppot_smooth)  >> 8);

    // Apply hysteresis and write back into existing globals (preserve expected ranges)
    uint8_t new_wavepot = (uint8_t)(wavepot_smooth >> 6); // previous code used >>6
    if (abs((int)new_wavepot - (int)wavepot) > (int)pot_hysteresis) wavepot = new_wavepot;

    uint16_t new_lfopot = (uint16_t)(lfopot_smooth);
    if (abs((int)new_lfopot - (int)lfopot) > (int)pot_hysteresis) lfopot = new_lfopot;

    uint16_t new_arppot = (uint16_t)(arppot_smooth);
    if (abs((int)new_arppot - (int)arppot) > (int)pot_hysteresis) arppot = new_arppot;
  } else {
    // alternate readings when oscswitch != 1
    wavepot = 127;
    waveoff = (analogRead(POT_WAVE_PIN)) + 128;
    lfopot = analogRead(POT_LFO_PIN) >> 2;
    arppot = 1;
    bpot = analogRead(POT_ARP_PIN);
    epot = bpot >> 5;
    fpot = (bpot << 12) - 4194304;
    gpot = bpot * 4;
  }
}

void CONTROL(){ control_poll(); }
