#include "sdmon.h"
#include <string.h>

bool SdMon::load(uint16_t, bool) { loaded = false; return false; }
void SdMon::unload() { if (data) { free(data); data = nullptr; } loaded = false; }
bool PmdMon::load(uint16_t, bool, bool) { loaded = false; idleH = 0; palCount = 0; blob = nullptr; memset(acts,0,sizeof(acts)); return false; }
void PmdMon::unload() { if (blob) { free(blob); blob = nullptr; } loaded = false; palCount = 0; memset(acts,0,sizeof(acts)); }
bool pmdHasShiny(uint16_t) { return false; }
bool SdThumbs::load() { loaded = false; return false; }
void SdThumbs::unload() { if (data) { free(data); data = nullptr; } loaded = false; count = 0; size = 0; }
const uint8_t *SdThumbs::get(int16_t) const { return nullptr; }
bool SdBg::load(int, uint8_t) { return false; }

SdThumbs thumbs;
SdBg bg;

bool sdBegin() { return false; }
bool sdSerialCommand(const String &) { return false; }
int16_t *sdLoadVoice(uint64_t, int, uint32_t &samples) { samples = 0; return nullptr; }
bool sdReady = false;
bool sdDirty = false;
