#pragma once
// Minimal Arduino compatibility shim for Android/NDK builds.
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <math.h>
#include <string>
#include <algorithm>

using std::string;
typedef bool boolean;
typedef uint8_t byte;

// Minimal Arduino String shim (just enough for common usage).
class String : public std::string {
public:
    String():std::string(){} 
    String(const char*s):std::string(s?s:""){}
    String(const std::string&s):std::string(s){}
    String(int v):std::string(std::to_string(v)){}
    String(unsigned int v):std::string(std::to_string(v)){}
    String(long v):std::string(std::to_string(v)){}
    String(unsigned long v):std::string(std::to_string(v)){}
    unsigned int length() const { return (unsigned int)size(); }
    const char* c_str() const { return std::string::c_str(); }
    int toInt() const { return atoi(std::string::c_str()); }
    String substring(unsigned int from, unsigned int to=(unsigned int)-1) const {
        if(from>=size()) return String(""); if(to>size()) to=size(); return String(std::string::substr(from,to-from)); }
};


#ifndef PI
#define PI 3.14159265358979323846
#endif
#define PROGMEM
#define F(x) (x)
#define pgm_read_byte(addr) (*(const uint8_t *)(addr))
#define pgm_read_word(addr) (*(const uint16_t *)(addr))
#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define INPUT_PULLUP 2

// Avoid min/max macros breaking std::min/std::max in C++ sources.
#ifdef __cplusplus
#include <type_traits>
template<typename A, typename B> static inline auto _tp_min(A a, B b) -> typename std::common_type<A,B>::type { return (a<b)?(A)a:(B)b; }
template<typename A, typename B> static inline auto _tp_max(A a, B b) -> typename std::common_type<A,B>::type { return (a>b)?(A)a:(B)b; }
#ifndef min
#define min(a,b) _tp_min((a),(b))
#endif
#ifndef max
#define max(a,b) _tp_max((a),(b))
#endif
#else
#ifndef min
#define min(a,b) ((a)<(b)?(a):(b))
#endif
#ifndef max
#define max(a,b) ((a)>(b)?(a):(b))
#endif
#endif
#ifndef constrain
#define constrain(amt,low,high) ((amt)<(low)?(low):((amt)>(high)?(high):(amt)))
#endif

unsigned long millis();
unsigned long micros();
void delay(unsigned long ms);
void yield();
long random(long max);
long random(long min, long max);
void randomSeed(unsigned long seed);
static inline long map(long x, long in_min, long in_max, long out_min, long out_max) {
    if (in_max == in_min) return out_min;
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

struct SerialStub {
    void begin(unsigned long) {}
    void print(const char *s);
    void print(int v);
    void print(unsigned int v);
    void print(long v);
    void print(unsigned long v);
    void println(const char *s = "");
    void println(int v);
    void println(unsigned long v);
    void printf(const char *fmt, ...);
    int available() { return 0; }
    int read() { return -1; }
};
extern SerialStub Serial;

static inline void pinMode(int, int) {}
static inline void digitalWrite(int, int) {}
static inline int digitalRead(int) { return 0; }
static inline void tone(int, int, int = 0) {}
static inline void noTone(int) {}
static inline void ledcWrite(int, int) {}
static inline uint32_t esp_random() { return (uint32_t)random(0, 0x7fffffff); }
static inline void esp_deep_sleep_start() {}

// Common ESP32 stubs
static inline uint32_t ESP_getFreeHeap() { return 999999; }
struct EspClass { uint32_t getFreeHeap() { return 999999; } uint32_t getFreePsram() { return 999999; } void restart(){} };
static EspClass ESP;
#define log_i(...) do{}while(0)
#define log_e(...) do{}while(0)
#define log_w(...) do{}while(0)

#include <stdlib.h>
static inline void* ps_malloc(size_t n){ return malloc(n); }
static inline void* ps_calloc(size_t n, size_t s){ return calloc(n,s); }
static inline bool psramFound(){ return false; }

#define IRAM_ATTR
#define DRAM_ATTR
#ifndef portTICK_PERIOD_MS
#define portTICK_PERIOD_MS 1
#endif
static inline uint32_t uxTaskGetStackHighWaterMark(void*) { return 9999; }
static inline uint32_t xTaskGetTickCount() { return millis(); }
typedef void* TaskHandle_t;


