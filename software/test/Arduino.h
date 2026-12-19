#ifndef ARDUINO_H_STUB
#define ARDUINO_H_STUB

#include <cstdint>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <string>
#include <cstdio>

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using byte = uint8_t;

// Minimal Arduino-like stubs for native unit tests
constexpr int INPUT = 0;
constexpr int OUTPUT = 1;
constexpr int INPUT_PULLUP = 2;
constexpr int LOW = 0;
constexpr int HIGH = 1;

inline void pinMode(int, int) {}
inline void digitalWrite(int, int) {}
inline int digitalRead(int){ return 1; }
inline void analogWrite(int, int) {}
inline int analogRead(int){ return 0; }
// controllable millis for tests
extern unsigned long test_millis;
inline unsigned long millis(){ return test_millis; }
inline void delay(unsigned long ms) { test_millis += ms; }
inline void vTaskDelay(unsigned long) {}

// Minimal Serial stub used by code under test
struct _SerialStub {
  void println(const char *s){ (void)std::printf("%s\n", s); }
  void println(const std::string &s){ (void)std::printf("%s\n", s.c_str()); }
  void println(int v){ (void)std::printf("%d\n", v); }
  void println(unsigned long v){ (void)std::printf("%lu\n", v); }
  void print(const char *s){ (void)std::printf("%s", s); }
};

extern _SerialStub Serial;

inline void randomSeed(unsigned long s){ std::srand((unsigned int)s); }
inline long random(long max){ return std::rand() % max; }
inline long random(long min, long max){ return min + (std::rand() % (max - min)); }

template<typename T>
inline T constrain(T x, T a, T b){ return x < a ? a : (x > b ? b : x); }

inline long map(long x, long in_min, long in_max, long out_min, long out_max){
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

// PROGMEM/pgm_read_byte compatibility
#define PROGMEM
#define pgm_read_byte(addr) (*(const unsigned char*)(addr))

#endif

