#pragma once
#include "FS.h"
class SDMMCClass : public FS {
public:
    bool begin(const char*="/sdcard", bool=true) { return false; }
    void end() {}
    uint8_t cardType() { return 0; }
};
static SDMMCClass SD_MMC;
#define CARD_NONE 0
