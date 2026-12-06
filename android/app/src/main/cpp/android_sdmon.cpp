#include "sdmon.h"
#include "pin_config.h"
#include "voice.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

bool sdReady = false;
bool sdDirty = false;
SdThumbs thumbs;
SdBg bg;

static char g_monsRoot[256] = "";

void tamapoke_set_mons_root(const char *filesDir) {
    if (!filesDir) return;
    snprintf(g_monsRoot, sizeof(g_monsRoot), "%s/mons", filesDir);
}

static FILE* openMons(const char *path) {
    // path like "/mons/p001.bin"
    char full[512];
    // try app files dir first
    if (g_monsRoot[0]) {
        // g_monsRoot already ends with /mons
        const char *name = path;
        // if path starts with /mons/, use just filename relative to g_monsRoot
        if (strncmp(path, "/mons/", 6) == 0) name = path + 6;
        else if (strncmp(path, "/mons", 5) == 0) name = path + 5;
        snprintf(full, sizeof(full), "%s/%s", g_monsRoot, name);
        FILE *f = fopen(full, "rb");
        if (f) return f;
    }
    // fallback: absolute path as given (e.g. /sdcard/TamaPoke/mons/...)
    FILE *f = fopen(path, "rb");
    if (f) return f;
    // fallback: /sdcard/TamaPoke + path
    snprintf(full, sizeof(full), "/sdcard/TamaPoke%s", path);
    f = fopen(full, "rb");
    if (f) return f;
    // fallback: /sdcard/TamaPoke/mons/<name>
    const char *name = strrchr(path, '/');
    if (name) name++; else name = path;
    snprintf(full, sizeof(full), "/sdcard/TamaPoke/mons/%s", name);
    return fopen(full, "rb");
}

static bool existsMons(const char *path) {
    FILE *f = openMons(path); if (!f) return false; fclose(f); return true;
}

bool SdMon::load(uint16_t, bool) { loaded = false; return false; }
void SdMon::unload() { if (data) { free(data); data = nullptr; } loaded = false; }

bool PmdMon::load(uint16_t dexNum, bool shiny, bool mega) {
  unload();
  char path[40];
  const char *pre = mega ? "m" : "p";
  snprintf(path, sizeof(path), "/mons/%s%s%03u.bin", pre, shiny ? "s" : "", dexNum);
  FILE *f = openMons(path);
  if (!f && shiny) {
    snprintf(path, sizeof(path), "/mons/%s%03u.bin", pre, dexNum);
    f = openMons(path);
  }
  if (!f) return false;
  fseek(f, 0, SEEK_END);
  long size = ftell(f);
  fseek(f, 0, SEEK_SET);
  if (size < 7 || size > 3L * 1024 * 1024) { fclose(f); return false; }
  blob = (uint8_t *)malloc((size_t)size);
  if (!blob || fread(blob, 1, (size_t)size, f) != (size_t)size || memcmp(blob, "TPK2", 4) != 0) {
    if (blob) { free(blob); blob = nullptr; }
    fclose(f); return false;
  }
  fclose(f);

  uint8_t nActs = blob[4];
  memcpy(&palCount, blob + 5, 2);
  if (palCount > 256 || (uint32_t)7 + palCount * 2 > (uint32_t)size) { unload(); return false; }
  memcpy(pal, blob + 7, palCount * 2);

  const uint8_t *p = blob + 7 + palCount * 2;
  const uint8_t *end = blob + size;
  for (uint8_t i = 0; i < nActs && p + 4 <= end; i++) {
    uint8_t id = p[0], w = p[1], h = p[2], nf = p[3];
    p += 4;
    if (id >= PMD_NACTS || nf > 24) { unload(); return false; }
    uint32_t bytes = (uint32_t)nf * 2 + (uint32_t)w * h * nf;
    if (w == 0 || h == 0 || nf == 0 || p + bytes > end) { unload(); return false; }
    PmdAct &a = acts[id];
    a.w = w; a.h = h; a.frames = nf;
    for (uint8_t k = 0; k < nf; k++) {
      a.ms[k] = p[0] | (p[1] << 8);
      if (a.ms[k] == 0) a.ms[k] = 100;
      p += 2;
    }
    a.data = p;
    p += (uint32_t)w * h * nf;
    uint8_t base = 1;
    for (uint8_t fi = 0; fi < nf; fi++) {
      const uint8_t *fr = a.data + (uint32_t)fi * w * h;
      for (int r = h - 1; r >= 0; r--) {
        bool any = false;
        for (int c = 0; c < w && !any; c++) if (fr[r * w + c] != 0xFF) any = true;
        if (any) { if (r + 1 > base) base = r + 1; break; }
      }
    }
    a.base = base;
  }
  idleH = 0;
  const PmdAct &q = acts[PMD_IDLE];
  int r0 = -1, r1 = -1;
  for (int r = 0; q.frames && r < q.h; r++)
    for (int c = 0; c < q.w; c++)
      if (q.data[r * q.w + c] != 0xFF) { if (r0 < 0) r0 = r; r1 = r; break; }
  if (r0 >= 0) idleH = r1 - r0 + 1;
  loaded = true;
  return true;
}

void PmdMon::unload() {
  if (blob) { free(blob); blob = nullptr; }
  for (auto &a : acts) { a.w = a.h = a.frames = a.base = 0; a.data = nullptr; }
  loaded = false; palCount = 0; idleH = 0;
}

bool pmdHasShiny(uint16_t dex) {
  char path[40]; snprintf(path, sizeof(path), "/mons/ps%03u.bin", dex);
  return existsMons(path);
}

void SdThumbs::unload() { if (data) { free(data); data = nullptr; } loaded = false; count = 0; size = 0; }

bool SdThumbs::load() {
  unload();
  FILE *f = openMons("/mons/thumbs.bin");
  if (!f) return false;
  fseek(f, 0, SEEK_END);
  long sz = ftell(f);
  fseek(f, 0, SEEK_SET);
  if (sz < 10 || sz > 2L * 1024 * 1024) { fclose(f); return false; }
  data = (uint8_t*)malloc((size_t)sz);
  if (!data || fread(data, 1, (size_t)sz, f) != (size_t)sz) { fclose(f); unload(); return false; }
  fclose(f);
  size = (uint32_t)sz;
  // header: count(2) + reserved(2) + offsets...
  if (size < 4) { unload(); return false; }
  memcpy(&count, data, 2);
  loaded = true;
  return true;
}

const uint8_t *SdThumbs::get(int16_t idx) const {
  if (!loaded || !data || idx < 0 || (uint16_t)idx >= count) return nullptr;
  uint32_t off = 0;
  uint32_t table = 4 + (uint32_t)count * 4;
  if (table > size) return nullptr;
  memcpy(&off, data + 4 + (uint32_t)idx * 4, 4);
  if (off == 0 || off >= size) return nullptr;
  return data + off;
}

bool SdBg::load(int r, uint8_t tint) {
  (void)r; (void)tint;
  return false;
}

bool sdBegin() { sdReady = true; return true; }
bool sdSerialCommand(const String &) { return false; }
int16_t *sdLoadVoice(uint64_t, int, uint32_t &samples) { samples = 0; return nullptr; }
