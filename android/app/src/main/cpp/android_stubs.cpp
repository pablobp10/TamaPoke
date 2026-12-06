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



#include "power.h"
#include "weather.h"
#include "farm.h"
#include "backup.h"
#include "wifisync.h"
#include "phonesteps.h"

__attribute__((weak)) Weather weatherNow() { Weather w; memset(&w,0,sizeof(w)); return w; }

__attribute__((weak)) bool farmReady() { return false; }
__attribute__((weak)) const FarmEntry &farmAt(int) { static FarmEntry r; memset(&r,0,sizeof(r)); return r; }
__attribute__((weak)) int farmCount() { return 0; }
__attribute__((weak)) bool farmPut(Pet&, const PetRec&) { return false; }
__attribute__((weak)) bool farmTake(Pet&, int16_t, PetRec&) { return false; }
__attribute__((weak)) bool farmLoad(Pet&) { return false; }

__attribute__((weak)) bool backupInfo(uint32_t &out) { out = 0; return false; }
__attribute__((weak)) bool backupPetRec(PetRec&, uint32_t) { return false; }
__attribute__((weak)) bool backupRestore() { return false; }
__attribute__((weak)) bool backupSave(uint32_t) { return false; }

__attribute__((weak)) bool wifiHasCreds() { return false; }
__attribute__((weak)) uint16_t phoneStepsCode() { return 0; }
__attribute__((weak)) void netRadioTake() {}
__attribute__((weak)) void netRadioGive() {}

#include "link.h"
#include "mailbox.h"
#include "memoir.h"

__attribute__((weak)) void linkStop() {}
__attribute__((weak)) void wifiPortalStart(bool) {}
__attribute__((weak)) void wifiPortalStop() {}
__attribute__((weak)) void lkPanel(const char*, const char*, const char*) {}
__attribute__((weak)) void openLink() {}
__attribute__((weak)) void linkTap(int16_t, int16_t) {}
__attribute__((weak)) void linkSwipe(int) {}
__attribute__((weak)) void linkFriendsLoad() {}
__attribute__((weak)) uint8_t linkFriendCount() { return 0; }
static LinkFriend _dummyFriend{};
__attribute__((weak)) const LinkFriend &linkFriendAt(uint8_t) { return _dummyFriend; }
__attribute__((weak)) bool linkSendGame(uint8_t, uint8_t, const uint8_t*, uint16_t, bool) { return false; }

__attribute__((weak)) bool farmPeek(int16_t, PetRec&) { return false; }
__attribute__((weak)) void mailSyncSoon() {}
__attribute__((weak)) bool mailFriendReady(uint64_t) { return false; }
__attribute__((weak)) bool mailPopArrivalId(uint32_t) { return false; }
__attribute__((weak)) int memoirCount() { return 0; }
__attribute__((weak)) bool memoirGet(int, MemRec&) { return false; }

#include "photos.h"

// link extras
__attribute__((weak)) int linkFriendNearby(uint8_t) { return -1; }
__attribute__((weak)) bool linkFriendRam(uint8_t) { return false; }
__attribute__((weak)) bool linkFriendTakeDay(uint8_t, uint8_t) { return false; }
__attribute__((weak)) uint8_t linkNearbyCount() { return 0; }
static LinkPeer _dummyPeer{};
__attribute__((weak)) const LinkPeer &linkNearby(uint8_t) { return _dummyPeer; }
static LinkPair _dummyPair{};
__attribute__((weak)) const LinkPair &linkPairing() { return _dummyPair; }
__attribute__((weak)) uint64_t linkSelfId() { return 0; }
__attribute__((weak)) void linkTouch() {}
__attribute__((weak)) const char *linkSelfName() { return ""; }
__attribute__((weak)) const char *linkPeerName() { return ""; }
__attribute__((weak)) uint8_t linkState() { return 0; }
__attribute__((weak)) bool linkFriendAdd(const LinkPeer&) { return false; }
__attribute__((weak)) void linkFriendDelete(uint8_t) {}
__attribute__((weak)) void linkFriendRename(uint8_t, const char*) {}
__attribute__((weak)) void linkUnpair() {}
__attribute__((weak)) void linkConnect(uint8_t) {}
__attribute__((weak)) void linkAccept() {}
__attribute__((weak)) bool linkPairReq(uint8_t) { return false; }
__attribute__((weak)) void linkResume() {}
__attribute__((weak)) void linkEnsure() {}
__attribute__((weak)) void linkService(uint32_t) {}

// mailbox extras
__attribute__((weak)) bool mailBoxFromWire(const uint8_t*, size_t, MailBox&) { return false; }
__attribute__((weak)) size_t mailBoxToWire(const MailBox&, uint8_t*, size_t) { return 0; }
__attribute__((weak)) bool mailFindArrival(uint8_t, MailMsg&, uint8_t) { return false; }
__attribute__((weak)) void mailLock() {}
__attribute__((weak)) void mailMyBox(MailBox&) {}
__attribute__((weak)) bool mailOutCancel(uint32_t) { return false; }
__attribute__((weak)) uint8_t mailOutCount(uint64_t) { return 0; }
__attribute__((weak)) bool mailOutHas(uint32_t) { return false; }
__attribute__((weak)) void mailSetFriendBox(uint64_t, const MailBox&) {}
__attribute__((weak)) void mailUnlock() {}

// photos
__attribute__((weak)) bool photoAdd(const FriendPhoto&) { return false; }
__attribute__((weak)) int photoCount() { return 0; }
__attribute__((weak)) bool photoGet(int, FriendPhoto&) { return false; }

__attribute__((weak)) bool mailSend(uint64_t, MailMsg, uint32_t*, bool) { return false; }
__attribute__((weak)) bool mailPeekArrival(MailMsg&, uint8_t) { return false; }
