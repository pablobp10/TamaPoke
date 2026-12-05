#pragma once
#include <stdint.h>
struct TwoWire { void begin(int=0,int=0){} void setClock(int){} };
static TwoWire Wire;
