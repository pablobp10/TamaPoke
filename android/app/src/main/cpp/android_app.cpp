#include "shim/Arduino_GFX_Library.h"
#include "shim/Preferences.h"
#include "pet.h"
#include "dex.h"
#include <android/log.h>
#include <stdio.h>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "TamaPoke", __VA_ARGS__)

static const int16_t SCREEN_W = 466;
static const int16_t SCREEN_H = 466;

extern Pet pet;
extern Arduino_GFX *gfx;
Arduino_GFX *g_gfx = nullptr; // alias exposed for JNI
volatile bool g_dirty = true;
static bool g_inited = false;
static uint32_t g_lastDrawMs = 0;

static uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b) {
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}

// Placeholder UI rendering real Pet state.
// TODO: port the original render/screens/touch .ino UI for full fidelity.
static void drawFrame() {
    if (!g_gfx) return;
    g_gfx->fillScreen(rgb565(10, 18, 28));

    g_gfx->setTextSize(2);
    g_gfx->setTextColor(rgb565(255, 220, 80));
    g_gfx->setCursor(20, 20);
    g_gfx->print("TamaPoke Android");

    const char *name = (pet.speciesId >= 1 && pet.speciesId <= DEX_COUNT) ? dexName(pet.speciesId) : "Huevo";
    g_gfx->setTextSize(2);
    g_gfx->setTextColor(rgb565(180, 255, 180));
    g_gfx->setCursor(20, 60);
    g_gfx->print(name);

    char buf[96];
    auto bar = [&](int y, const char *label, int v, uint16_t c) {
        g_gfx->setTextSize(2);
        g_gfx->setTextColor(rgb565(220,220,220));
        g_gfx->setCursor(20, y); g_gfx->print(label);
        int bw = 240, bh = 14, bx = 120, by = y + 2;
        g_gfx->drawRoundRect(bx, by, bw, bh, 4, rgb565(80,80,80));
        int fill = (v * (bw - 4)) / 100; if (fill < 0) fill = 0; if (fill > bw-4) fill = bw-4;
        if (fill > 0) g_gfx->fillRoundRect(bx + 2, by + 2, fill, bh - 4, 3, c);
        snprintf(buf, sizeof(buf), " %d", v);
        g_gfx->setCursor(bx + bw + 8, y); g_gfx->print(buf);
    };
    bar(110, "FOOD", pet.fullness, rgb565(255,160,60));
    bar(140, "JOY ", pet.joy,      rgb565(255,220,60));
    bar(170, "ENE ", pet.energy,   rgb565(80,200,255));
    bar(200, "HYG ", pet.hygiene,  rgb565(120,255,140));

    g_gfx->setTextSize(2);
    g_gfx->setTextColor(rgb565(160,160,160));
    g_gfx->setCursor(20, 250);
    snprintf(buf, sizeof(buf), "Peso %d  Edad %lum", pet.weight, (unsigned long)pet.ageMinutes);
    g_gfx->print(buf);

    g_gfx->setCursor(20, 280);
    snprintf(buf, sizeof(buf), "Shiny %s  Dormido %s", pet.shiny ? "SI" : "no", pet.sleeping ? "SI" : "no");
    g_gfx->print(buf);

    g_gfx->setTextColor(rgb565(120,120,140));
    g_gfx->setCursor(20, 380);
    g_gfx->print("Port en progreso:");
    g_gfx->setCursor(20, 405);
    g_gfx->print("logica OK, UI original");
    g_gfx->setCursor(20, 430);
    g_gfx->print("pendiente de portar.");
}

void app_init(const char *filesDir) {
    (void)filesDir;
    if (!g_gfx) g_gfx = new Arduino_GFX(SCREEN_W, SCREEN_H);
    gfx = g_gfx;
    g_gfx->begin();
    if (!g_inited) {
        pet.begin();
        g_inited = true;
        LOGI("Pet loaded: species=%d age=%lu", (int)pet.speciesId, (unsigned long)pet.ageMinutes);
    }
    g_dirty = true;
    drawFrame();
}

extern bool render(); // from render.ino
void app_tick(uint64_t nowMs) {
    if (!g_inited) return;
    pet.update(millis());
    // Try the real render; fallback to placeholder if it does nothing.
    if (!render()) {
        uint32_t now = (uint32_t)nowMs;
        if ((uint32_t)(now - g_lastDrawMs) >= 500) { g_lastDrawMs = now; drawFrame(); }
    } else {
        g_dirty = true;
    }
}

void app_touch(int action, int x, int y) {
    (void)x; (void)y;
    // TODO: map to original touch handlers (pet_anim/screens/touch.ino).
    // Minimal proof: tap toggles sleep.
    if (action == 0) {
        pet.sleeping = !pet.sleeping;
        g_dirty = true;
        drawFrame();
    }
}
