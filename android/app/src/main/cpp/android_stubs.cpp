#include "shim/Arduino.h"
#include "pet.h"

// Stubs for hardware-only firmware functions not yet ported to Android.
// Weak symbols let real .ino definitions win when they are bundled.

__attribute__((weak)) bool wifiPortalActive() { return false; }
__attribute__((weak)) void renderWifiPortal() {}
__attribute__((weak)) bool runChessSync(bool) { return false; }
__attribute__((weak)) void stackchanService() {}

__attribute__((weak)) bool linkActive() { return false; }
__attribute__((weak)) void renderLink() {}
__attribute__((weak)) void renderFriends() {}

__attribute__((weak)) void renderStandby() {}
__attribute__((weak)) void netSleepGive() {}

// gTouchIrq defined in TamaPoke.ino / touch path

// Entry points (weak so real implementations in .ino bundle override them)
__attribute__((weak)) void renderShop() {}
__attribute__((weak)) void renderFarm() {}
__attribute__((weak)) void renderSports() {}
__attribute__((weak)) void renderGyms() {}
__attribute__((weak)) void renderFun() {}
__attribute__((weak)) void renderHub() {}
__attribute__((weak)) void renderGallery() {}
__attribute__((weak)) void renderKeyboard() {}
__attribute__((weak)) void renderStats() {}
__attribute__((weak)) void renderClock() {}
__attribute__((weak)) void renderCard() {}
__attribute__((weak)) void renderGuestScene(uint32_t) {}
__attribute__((weak)) void renderStarterSelect() {}
__attribute__((weak)) void renderScene() {}
__attribute__((weak)) void renderSceneAsk() {}
__attribute__((weak)) bool guestSceneOn() { return false; }
__attribute__((weak)) void handleTouch() {}
__attribute__((weak)) bool staticScreen() { return false; }
__attribute__((weak)) uint32_t screenKey() { return 0; }
__attribute__((weak)) void flushIfDue() {}
__attribute__((weak)) bool render() { return false; }

#include "rtcbat.h"
bool rtcBegin() { return false; }
uint32_t rtcEpoch() { return (uint32_t)(millis()/1000 + 1700000000UL); }
void rtcSetEpoch(uint32_t) {}
bool batBegin() { return false; }
void pmuEnablePanel() {}
void batSetPollMs(uint32_t) {}
int batPercent() { return -1; }
bool batCharging() { return false; }
int batMillivolts() { return 0; }
bool batShouldShutdown() { return false; }
void batPowerOff() {}
bool usbPresent() { return true; }
bool usbPresentNow() { return true; }
void pwrSetup() {}
bool pwrShortPressed() { return false; }
void powerBootLog(uint32_t) {}
void powerReport() {}
