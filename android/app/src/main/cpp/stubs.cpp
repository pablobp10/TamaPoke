#include "Arduino.h"
#include "audio.h"
#include <stdint.h>
#include <stdlib.h>

// Stubs for hardware-bound symbols referenced by portable logic modules.
// Replace with real Android implementations as the port progresses.

void audioBegin() {}
void sfxPlay(uint8_t) {}
void audioSetEnabled(bool) {}
bool audioEnabled() { return false; }
void audioSetVolume(uint8_t) {}
uint8_t audioVolume() { return 0; }
void audioSetSleeping(bool) {}
bool audioBusy() { return false; }
void audioSetIdle(bool) {}
bool voicePlay(int16_t *pcm, uint32_t) { free(pcm); return false; }

// Legacy names (in case any code uses them)
void audioBeep(int, int) {}
void audioPlay(const void*, int) {}
void audioStop() {}
void stackchanSay(const char*) {}
