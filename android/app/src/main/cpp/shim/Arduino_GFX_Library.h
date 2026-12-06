#pragma once
// Minimal Arduino_GFX-compatible shim that renders into an RGB565 framebuffer.
// Only the subset used by TamaPoke is implemented.
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "Arduino.h"

class Arduino_GFX {
public:
    Arduino_GFX(int16_t w, int16_t h);
    virtual ~Arduino_GFX();
    bool begin(uint32_t speed = 0);
    void fillScreen(uint16_t color);
    void drawPixel(int16_t x, int16_t y, uint16_t color);
    void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color);
    void drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color);
    void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color);
    void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
    void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
    void drawRoundRect(int16_t x, int16_t y, int16_t w, int16_t h, int16_t r, uint16_t color);
    void fillRoundRect(int16_t x, int16_t y, int16_t w, int16_t h, int16_t r, uint16_t color);
    void drawCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color);
    void fillCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color);
    void drawEllipse(int16_t x0, int16_t y0, int16_t rx, int16_t ry, uint16_t color);
    void fillEllipse(int16_t x0, int16_t y0, int16_t rx, int16_t ry, uint16_t color);
    void fillTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t color);

    void setCursor(int16_t x, int16_t y) { cursor_x = x; cursor_y = y; }
    int16_t getCursorX() const { return cursor_x; }
    int16_t getCursorY() const { return cursor_y; }
    void setTextColor(uint16_t c) { textcolor = c; textbgcolor = c; textbg = false; }
    void setTextColor(uint16_t c, uint16_t bg) { textcolor = c; textbgcolor = bg; textbg = true; }
    void setTextSize(uint8_t s) { textsize = s ? s : 1; }
    void setFont(const void *f = nullptr) { font = f; /* custom fonts TODO */ }
    void setUTF8Print(bool) {}
    void print(const char *s);
    void print(const String &s);
    void print(int v);
    void print(unsigned int v);
    void print(long v);
    void print(unsigned long v);
    void println(const char *s = "");
    void println(int v);
    void println(unsigned long v);
    void getTextBounds(const char *str, int16_t x, int16_t y, int16_t *x1, int16_t *y1, uint16_t *w, uint16_t *h);

    void draw16bitRGBBitmap(int16_t x, int16_t y, const uint16_t *bitmap, int16_t w, int16_t h) {
        for(int16_t j=0;j<h;j++) for(int16_t i=0;i<w;i++) rawPixel(x+i,y+j,bitmap[j*w+i]);
    }
    void draw16bitRGBBitmap(int16_t x, int16_t y, uint16_t *bitmap, int16_t w, int16_t h) {
        draw16bitRGBBitmap(x,y,(const uint16_t*)bitmap,w,h);
    }
    void flush() { /* framebuffer is read directly by JNI */ }
    uint16_t *getFramebuffer() { return fb; }
    int16_t width() const { return _w; }
    int16_t height() const { return _h; }

protected:
    int16_t _w, _h;
    uint16_t *fb = nullptr;
    int16_t cursor_x = 0, cursor_y = 0;
    uint16_t textcolor = 0xFFFF, textbgcolor = 0;
    uint8_t textsize = 1;
    bool textbg = false;
    const void *font = nullptr;
    void drawChar(int16_t x, int16_t y, unsigned char c, uint16_t color, uint16_t bg, uint8_t size);
    inline bool inBounds(int16_t x, int16_t y) const { return x >= 0 && x < _w && y >= 0 && y < _h; }
    inline void rawPixel(int16_t x, int16_t y, uint16_t color) { if ((unsigned)x < (unsigned)_w && (unsigned)y < (unsigned)_h) fb[y*_w + x] = color; }
};

// Aliases so firmware code that refers to Arduino_Canvas compiles against the shim.
using Arduino_Canvas = Arduino_GFX;
class Arduino_DataBus {};
class Arduino_ESP32QSPI : public Arduino_DataBus { public: Arduino_ESP32QSPI(int,int,int,int,int,int){} };
class Arduino_CO5300 { public: Arduino_CO5300(void*,int,int,int,int,int,int,int,int){} };


#ifndef RGB565_BLACK
#define RGB565_BLACK 0x0000
#define RGB565_WHITE 0xFFFF
#define RGB565_RED   0xF800
#define RGB565_GREEN 0x07E0
#define RGB565_BLUE  0x001F
#endif
