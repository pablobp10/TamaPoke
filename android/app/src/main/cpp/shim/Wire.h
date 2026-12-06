#pragma once
#include <stdint.h>
struct TwoWire {
    void begin(int=0,int=0){} void setClock(int){}
    void beginTransmission(int){} uint8_t endTransmission(bool=true){return 0;}
    size_t write(uint8_t){return 1;} size_t write(const uint8_t*,size_t n){return n;}
    int requestFrom(int,int){return 0;} int available(){return 0;} int read(){return -1;}
};
static TwoWire Wire;
