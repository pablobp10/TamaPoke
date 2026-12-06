#include <android/log.h>
#include <stdint.h>
#include <string.h>

#include "shim/Arduino_GFX_Library.h"
#include "pet.h"

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "TamaPoke", __VA_ARGS__)

Arduino_GFX *g_gfx = nullptr;
volatile bool g_dirty = true;

static int g_w = 466;
static int g_h = 466;
static bool g_inited = false;
static uint32_t g_lastDrawMs = 0;

extern Pet pet; // defined in TamaPoke.ino
extern Arduino_GFX *gfx; // firmware global
extern void androidSetTouch(int16_t x, int16_t y, bool down);
extern void handleTouch();
extern bool render();
void tamapoke_set_mons_root(const char *filesDir);

static uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b) {
    return (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}

static void drawFramePlaceholder() {
    if (!g_gfx) return;
    g_gfx->fillScreen(rgb565(18, 20, 28));
    g_gfx->setTextSize(2);
    g_gfx->setTextColor(rgb565(255, 220, 120));
    g_gfx->setCursor(20, 30);
    g_gfx->print("TamaPoke (Android)");

    g_gfx->setTextSize(1);
    g_gfx->setTextColor(rgb565(200, 200, 200));
    g_gfx->setCursor(20, 70);
    g_gfx->print("Port WIP - firmware UI fallback");

    char buf[96];
    g_gfx->setCursor(20, 110);
    snprintf(buf, sizeof(buf), "Species: %d  Age(min): %lu", (int)pet.speciesId, (unsigned long)pet.ageMinutes);
    g_gfx->print(buf);
    g_gfx->setCursor(20, 130);
    snprintf(buf, sizeof(buf), "Hunger: %d  Joy: %d  Energy: %d", (int)pet.fullness, (int)pet.joy, (int)pet.energy);
    g_gfx->print(buf);
    g_gfx->setCursor(20, 150);
    snprintf(buf, sizeof(buf), "Hygiene: %d  Sleeping: %s", (int)pet.hygiene, pet.sleeping ? "yes" : "no");
    g_gfx->print(buf);
    g_dirty = true;
}

void app_init(const char *filesDir) {
    if (g_inited) return;
    tamapoke_set_mons_root(filesDir);
    g_gfx = new Arduino_GFX(g_w, g_h);
    g_gfx->begin();
    gfx = g_gfx; // wire firmware global to our framebuffer
    pet.begin();
    // ensureMon() is defined inside firmware bundle; render() will still draw UI.
    if (!render()) drawFramePlaceholder();
    g_inited = true;
    LOGI("Pet loaded: species=%d age=%lu", (int)pet.speciesId, (unsigned long)pet.ageMinutes);
}

void app_tick(uint64_t nowMs) {
    if (!g_inited) return;
    pet.update(millis());
    handleTouch();
    bool drew = render();
    if (!drew) {
        uint32_t now = (uint32_t)nowMs;
        if ((uint32_t)(now - g_lastDrawMs) >= 500) { g_lastDrawMs = now; drawFramePlaceholder(); }
    } else {
        g_dirty = true;
    }
}

void app_touch(int action, int x, int y) {
    if (!g_inited) return;
    // action: 0=down,1=move,2=up
    bool down = (action == 0 || action == 1);
    androidSetTouch((int16_t)x, (int16_t)y, down);
    handleTouch();
    g_dirty = true;
}
