#ifndef FREERTOS_QUEUE_H
#define FREERTOS_QUEUE_H

#include <deque>
#include <vector>
#include <cstring>
#include <cstddef>

typedef unsigned int TickType_t;
typedef int BaseType_t;
typedef void* QueueHandle_t;

#define pdTRUE 1
#define pdFALSE 0
#define pdMS_TO_TICKS(x) (x)
#define portYIELD_FROM_ISR()

struct SimpleQueue {
  size_t itemSize;
  std::deque<std::vector<char>> dq;
};

inline QueueHandle_t xQueueCreate(size_t uxQueueLength, size_t uxItemSize) {
  (void)uxQueueLength;
  SimpleQueue* q = new SimpleQueue();
  q->itemSize = uxItemSize;
  return (QueueHandle_t)q;
}

inline BaseType_t xQueueSend(QueueHandle_t qh, const void* item, TickType_t) {
  if (!qh) return pdFALSE;
  SimpleQueue* q = (SimpleQueue*)qh;
  std::vector<char> buf(q->itemSize);
  if (item && q->itemSize) std::memcpy(buf.data(), item, q->itemSize);
  q->dq.push_back(std::move(buf));
  return pdTRUE;
}

inline BaseType_t xQueueSendFromISR(QueueHandle_t qh, const void* item, BaseType_t* higher) {
  if (higher) *higher = pdFALSE;
  return xQueueSend(qh, item, 0);
}

inline BaseType_t xQueueReceive(QueueHandle_t qh, void* out, TickType_t) {
  if (!qh) return pdFALSE;
  SimpleQueue* q = (SimpleQueue*)qh;
  if (q->dq.empty()) return pdFALSE;
  auto buf = q->dq.front(); q->dq.pop_front();
  if (out && q->itemSize) std::memcpy(out, buf.data(), q->itemSize);
  return pdTRUE;
}

#endif
