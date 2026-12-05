#pragma once
#include <stdint.h>
struct TouchPoint { int16_t x=0,y=0; };
class TouchDrvCST92xx {
public:
    bool begin(void*,int=0,int=0) { return false; }
    bool isPressed() { return false; }
    uint8_t getPoint(TouchPoint* pts, uint8_t max=1) { (void)pts; (void)max; return 0; }
};
