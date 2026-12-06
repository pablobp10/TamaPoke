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

#include "weather.h"
#include "farm.h"
#include "backup.h"
#include "wifisync.h"
#include "phonesteps.h"

// Weather
__attribute__((weak)) WeatherNow weatherNow() { return WeatherNow(); }

// Farm (real impl in farm.cpp, but farm.cpp depends on SD/FS)
__attribute__((weak)) bool farmReady() { return false; }
__attribute__((weak)) const PetRec &farmAt(int) { static PetRec r; return r; }
__attribute__((weak)) int farmCount() { return 0; }
__attribute__((weak)) bool farmPut(Pet&, const PetRec&) { return false; }
__attribute__((weak)) bool farmTake(Pet&, int16_t, PetRec&) { return false; }
__attribute__((weak)) void farmLoad() {}
__attribute__((weak)) bool farmSave() { return false; }
__attribute__((weak)) bool farmBegins() { return false; }

// Backup
__attribute__((weak)) bool backupInfo(uint32_t &out) { out = 0; return false; }
__attribute__((weak)) bool backupPetRec(PetRec&, uint32_t) { return false; }
__attribute__((weak)) bool backupRestore() { return false; }
__attribute__((weak)) bool backupSave(uint32_t) { return false; }

// WiFi / net
__attribute__((weak)) bool wifiHasCreds() { return false; }
__attribute__((weak)) const char *phoneStepsCode() { return ""; }
__attribute__((weak)) bool netRadioTake() { return false; }
__attribute__((weak)) void netRadioGive() {}

#include "power.h"
__attribute__((weak)) PowerCtx powerCtx(uint32_t) { PowerCtx c; return c; }
__attribute__((weak)) uint32_t frameIntervalMs(const PowerCtx&) { return 100; }
__attribute__((weak)) bool standbyClock(const PowerCtx&) { return false; }
__attribute__((weak)) uint32_t idleDelayMs(const PowerCtx&) { return 100; }

