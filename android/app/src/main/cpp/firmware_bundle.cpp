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
void printT(long v);
void printT(unsigned long v);
void centerT(const char *s, int y, int x0 = 0, int w = 466);
void startBath(bool limpiar);
void startBathClean();
void react(uint8_t act, uint32_t ms, const char *say);
uint32_t pmdActTotalMs(const PmdAct &a);
void showEmote(uint8_t e, uint32_t ms);
int sceneHour();
void drawMap(const char *const *map, int n, int x, int y, int s, bool silhouette);
void drawEvolveFX(uint32_t now);
void drawSantaHat(int x, int y);
void drawPartyHat(int x, int y);
void drawAccessory(uint8_t a, int x, int y);
void drawSparkles(int cx, int topY, uint32_t now);
void drawLevelUp(int cx, int topY, uint32_t now);
void drawBubble(int cx, int topY);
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

// Android-only bootstrap (runs inside firmware TU so it can call .ino globals/functions)
extern "C" void androidFirmwareBoot() {
    ensureMon();
}
