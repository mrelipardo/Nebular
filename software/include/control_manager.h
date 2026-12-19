#pragma once
#include <stdint.h>

// Control IDs (extendable)
#define CONTROL_LFO       0
#define CONTROL_ARP       1
#define CONTROL_WAVE      2
#define CONTROL_POLYPHONY 3
#define CONTROL_MAX       16

typedef enum { CTRL_SET = 0, CTRL_REMAP_CC = 1 } CtrlType;

typedef struct {
  CtrlType type;
  uint8_t controlId;    // CONTROL_* id
  int32_t value;        // semantic value (0..1023 or other)
  uint32_t timestamp;   // millis()
} ControlMsg;

// Initialize control manager and its queue. Call from setup() (core 0).
void control_init();

// Send control message from task context (non-blocking preferred).
bool control_send(const ControlMsg *msg, uint32_t timeout_ms);

// Send control message from ISR context.
bool control_send_from_isr(const ControlMsg *msg);

// Called from the audio task (core 1) to drain pending control messages
// and apply them to internal shadow state. Should be called frequently.
void control_drain_apply();

// Snapshot API for web UI: fills provided arrays (caller-provided buffers)
void control_get_snapshot(int32_t out_remote[CONTROL_MAX], int32_t out_effective[CONTROL_MAX]);

// Poll controls: drain queue, sample ADCs, apply EMA smoothing and hysteresis.
// Call from the audio task (core 1) at regular intervals.
void control_poll();

// Uppercase helper to match existing module naming (call from audio task)
void CONTROL();
