#include "Arduino.h"
#include <android/log.h>
#include <time.h>
#include <stdarg.h>
#include <stdlib.h>

static uint64_t s_startMs = 0;
static uint64_t nowMsReal() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000ULL + (uint64_t)ts.tv_nsec / 1000000ULL;
}
// Called by jni_bridge to align Arduino millis() with Android time.
void tamapoke_shim_set_time(uint64_t nowMs) { s_startMs = nowMs - nowMsReal(); /* not used; simpler: */ }
static uint64_t baseMs() {
    static uint64_t b = 0;
    if (b == 0) b = nowMsReal();
    return b;
}
unsigned long millis() { return (unsigned long)(nowMsReal() - baseMs()); }
unsigned long micros() {
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    return (unsigned long)(ts.tv_sec * 1000000UL + ts.tv_nsec / 1000UL);
}
void delay(unsigned long ms) {
    struct timespec ts; ts.tv_sec = ms / 1000; ts.tv_nsec = (long)(ms % 1000) * 1000000L;
    nanosleep(&ts, nullptr);
}
void yield() {}

long random(long maxv) {
    if (maxv <= 0) return 0;
    return (long)(rand() % maxv);
}
long random(long minv, long maxv) {
    if (maxv <= minv) return minv;
    return minv + random(maxv - minv);
}
void randomSeed(unsigned long seed) { srand((unsigned int)seed); }

SerialStub Serial;
static void log_print(const char *s) { __android_log_print(ANDROID_LOG_INFO, "TamaPoke", "%s", s); }
void SerialStub::print(const char *s) { log_print(s ? s : ""); }
void SerialStub::print(int v) { __android_log_print(ANDROID_LOG_INFO, "TamaPoke", "%d", v); }
void SerialStub::print(unsigned int v) { __android_log_print(ANDROID_LOG_INFO, "TamaPoke", "%u", v); }
void SerialStub::print(long v) { __android_log_print(ANDROID_LOG_INFO, "TamaPoke", "%ld", v); }
void SerialStub::print(unsigned long v) { __android_log_print(ANDROID_LOG_INFO, "TamaPoke", "%lu", v); }
void SerialStub::println(const char *s) { __android_log_print(ANDROID_LOG_INFO, "TamaPoke", "%s", s ? s : ""); }
void SerialStub::println(int v) { __android_log_print(ANDROID_LOG_INFO, "TamaPoke", "%d", v); }
void SerialStub::println(unsigned long v) { __android_log_print(ANDROID_LOG_INFO, "TamaPoke", "%lu", v); }
void SerialStub::printf(const char *fmt, ...) {
    char buf[512];
    va_list ap; va_start(ap, fmt); vsnprintf(buf, sizeof(buf), fmt, ap); va_end(ap);
    __android_log_print(ANDROID_LOG_INFO, "TamaPoke", "%s", buf);
}
