// Android NDK bundle: compile the original firmware UI as a single translation unit.
// Arduino concatenates the main .ino first, then other .ino files alphabetically.
// Hardware-specific sections are guarded with TAMAPOKE_ANDROID in the source files.

#include "TamaPoke.ino"

// Forward declarations to reduce ordering issues across .ino files.
void setSize(uint8_t n);
void setCur(int x, int y);
int textW(const char *s);
int textH();
void printT(const char *s);
void printT(int v);
void printT(const String &s);
void centerT(const char *s, int y, int x0 = 0, int w = 466);
void startBath();
void react(uint8_t act, uint32_t now);
uint32_t pmdActTotalMs(const PmdAct &a);
void showEmote(uint8_t e, uint32_t now, uint32_t ms = 1500);
int sceneHour(uint32_t now);
void heartShape(int cx, int cy, int s, uint16_t color);
void drawMap(int bg, int groundY);
void drawEvolveFX(int16_t cx, int16_t cy, uint16_t glow);
void drawSantaHat(int16_t x, int16_t y, int16_t w);
void drawPartyHat(int16_t x, int16_t y, int16_t w);
void drawAccessory(int16_t x, int16_t y, int16_t w, uint8_t kind);
void drawSparkles(int16_t x, int16_t y, int16_t w, int16_t h, uint32_t now);
void drawLevelUp(uint32_t now);
void drawBubble(uint32_t now);
struct PowerCtx;
PowerCtx powerCtx(uint32_t now);
int16_t sceneGroundY(int16_t petY);
void drawSceneBg();
void drawPet();
void drawHud();
void drawButtons();
bool screenAsleep();
void loadCurrentMon();
void syncMon();
void flushIfDue();

// Helpers first (other .ino files depend on these).
#include "text.ino"
#include "pet_anim.ino"
#include "scene.ino"
#include "screens.ino"
#include "render.ino"
#include "touch.ino"
#include "pokedex.ino"
#include "shop.ino"

// Feature UI
#include "console.ino"
#include "farm_ui.ino"
#include "friend_play.ino"
#include "fun.ino"
#include "guest_scene.ino"
#include "guest_ui.ino"
#include "gyms.ino"
#include "link_ui.ino"
#include "mail_ui.ino"
#include "sports.ino"
#include "wifi_ui.ino"
