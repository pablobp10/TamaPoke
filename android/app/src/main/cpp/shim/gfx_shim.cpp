#include "Arduino_GFX_Library.h"
#include <algorithm>
#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif

// Minimal 5x7 ASCII font (Adafruit GFX style subset). glyph: 5 columns, bits 0..6 = rows.
static const uint8_t font5x7[] = {
    0x00,0x00,0x00,0x00,0x00, // ' '
    0x00,0x00,0x5F,0x00,0x00, // '!'
    0x00,0x07,0x00,0x07,0x00, // '"'
    0x14,0x7F,0x14,0x7F,0x14, // '#'
    0x24,0x2A,0x7F,0x2A,0x12, // '$'
    0x23,0x13,0x08,0x64,0x62, // '%'
    0x36,0x49,0x55,0x22,0x50, // '&'
    0x00,0x05,0x03,0x00,0x00, // '\''
    0x00,0x1C,0x22,0x41,0x00, // '('
    0x00,0x41,0x22,0x1C,0x00, // ')'
    0x14,0x08,0x3E,0x08,0x14, // '*'
    0x08,0x08,0x3E,0x08,0x08, // '+'
    0x00,0x50,0x30,0x00,0x00, // ','
    0x08,0x08,0x08,0x08,0x08, // '-'
    0x00,0x60,0x60,0x00,0x00, // '.'
    0x20,0x10,0x08,0x04,0x02, // '/'
    0x3E,0x51,0x49,0x45,0x3E, // '0'
    0x00,0x42,0x7F,0x40,0x00, // '1'
    0x42,0x61,0x51,0x49,0x46, // '2'
    0x21,0x41,0x45,0x4B,0x31, // '3'
    0x18,0x14,0x12,0x7F,0x10, // '4'
    0x27,0x45,0x45,0x45,0x39, // '5'
    0x3C,0x4A,0x49,0x49,0x30, // '6'
    0x01,0x71,0x09,0x05,0x03, // '7'
    0x36,0x49,0x49,0x49,0x36, // '8'
    0x06,0x49,0x49,0x29,0x1E, // '9'
    0x00,0x36,0x36,0x00,0x00, // ':'
    0x00,0x56,0x36,0x00,0x00, // ';'
    0x08,0x14,0x22,0x41,0x00, // '<'
    0x14,0x14,0x14,0x14,0x14, // '='
    0x00,0x41,0x22,0x14,0x08, // '>'
    0x02,0x01,0x51,0x09,0x06, // '?'
    0x32,0x49,0x79,0x41,0x3E, // '@'
    0x7E,0x11,0x11,0x11,0x7E, // 'A'
    0x7F,0x49,0x49,0x49,0x36, // 'B'
    0x3E,0x41,0x41,0x41,0x22, // 'C'
    0x7F,0x41,0x41,0x22,0x1C, // 'D'
    0x7F,0x49,0x49,0x49,0x41, // 'E'
    0x7F,0x09,0x09,0x09,0x01, // 'F'
    0x3E,0x41,0x49,0x49,0x7A, // 'G'
    0x7F,0x08,0x08,0x08,0x7F, // 'H'
    0x00,0x41,0x7F,0x41,0x00, // 'I'
    0x20,0x40,0x41,0x3F,0x01, // 'J'
    0x7F,0x08,0x14,0x22,0x41, // 'K'
    0x7F,0x40,0x40,0x40,0x40, // 'L'
    0x7F,0x02,0x0C,0x02,0x7F, // 'M'
    0x7F,0x04,0x08,0x10,0x7F, // 'N'
    0x3E,0x41,0x41,0x41,0x3E, // 'O'
    0x7F,0x09,0x09,0x09,0x06, // 'P'
    0x3E,0x41,0x51,0x21,0x5E, // 'Q'
    0x7F,0x09,0x19,0x29,0x46, // 'R'
    0x46,0x49,0x49,0x49,0x31, // 'S'
    0x01,0x01,0x7F,0x01,0x01, // 'T'
    0x3F,0x40,0x40,0x40,0x3F, // 'U'
    0x1F,0x20,0x40,0x20,0x1F, // 'V'
    0x3F,0x40,0x38,0x40,0x3F, // 'W'
    0x63,0x14,0x08,0x14,0x63, // 'X'
    0x07,0x08,0x70,0x08,0x07, // 'Y'
    0x61,0x51,0x49,0x45,0x43, // 'Z'
    0x00,0x7F,0x41,0x41,0x00, // '['
    0x02,0x04,0x08,0x10,0x20, // '\'
    0x00,0x41,0x41,0x7F,0x00, // ']'
    0x04,0x02,0x01,0x02,0x04, // '^'
    0x40,0x40,0x40,0x40,0x40, // '_'
    0x00,0x01,0x02,0x04,0x00, // '`'
    0x20,0x54,0x54,0x54,0x78, // 'a'
    0x7F,0x48,0x44,0x44,0x38, // 'b'
    0x38,0x44,0x44,0x44,0x20, // 'c'
    0x38,0x44,0x44,0x48,0x7F, // 'd'
    0x38,0x54,0x54,0x54,0x18, // 'e'
    0x08,0x7E,0x09,0x01,0x02, // 'f'
    0x0C,0x52,0x52,0x52,0x3E, // 'g'
    0x7F,0x08,0x04,0x04,0x78, // 'h'
    0x00,0x44,0x7D,0x40,0x00, // 'i'
    0x20,0x40,0x44,0x3D,0x00, // 'j'
    0x7F,0x10,0x28,0x44,0x00, // 'k'
    0x00,0x41,0x7F,0x40,0x00, // 'l'
    0x7C,0x04,0x18,0x04,0x78, // 'm'
    0x7C,0x08,0x04,0x04,0x78, // 'n'
    0x38,0x44,0x44,0x44,0x38, // 'o'
    0x7C,0x14,0x14,0x14,0x08, // 'p'
    0x08,0x14,0x14,0x18,0x7C, // 'q'
    0x7C,0x08,0x04,0x04,0x08, // 'r'
    0x48,0x54,0x54,0x54,0x20, // 's'
    0x04,0x3F,0x44,0x40,0x20, // 't'
    0x3C,0x40,0x40,0x20,0x7C, // 'u'
    0x1C,0x20,0x40,0x20,0x1C, // 'v'
    0x3C,0x40,0x30,0x40,0x3C, // 'w'
    0x44,0x28,0x10,0x28,0x44, // 'x'
    0x0C,0x50,0x50,0x50,0x3C, // 'y'
    0x44,0x64,0x54,0x4C,0x44, // 'z'
    0x00,0x08,0x36,0x41,0x00, // '{'
    0x00,0x00,0x7F,0x00,0x00, // '|'
    0x00,0x41,0x36,0x08,0x00, // '}'
    0x10,0x08,0x08,0x10,0x08, // '~'
};

Arduino_GFX::Arduino_GFX(int16_t w, int16_t h) : _w(w), _h(h) { fb = new uint16_t[w * h]; memset(fb, 0, w*h*2); }
Arduino_GFX::~Arduino_GFX() { delete[] fb; }
bool Arduino_GFX::begin(uint32_t) { return true; }
void Arduino_GFX::fillScreen(uint16_t color) { for (int i=0;i<_w*_h;i++) fb[i]=color; }
void Arduino_GFX::drawPixel(int16_t x, int16_t y, uint16_t color) { rawPixel(x,y,color); }
void Arduino_GFX::drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color) {
    if (y<0||y>=_h) return; int16_t x0=x<0?0:x; int16_t x1=(x+w)>_w?_w:(x+w); for(int16_t i=x0;i<x1;i++) fb[y*_w+i]=color;
}
void Arduino_GFX::drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color) {
    if (x<0||x>=_w) return; int16_t y0=y<0?0:y; int16_t y1=(y+h)>_h?_h:(y+h); for(int16_t i=y0;i<y1;i++) fb[i*_w+x]=color;
}
void Arduino_GFX::drawLine(int16_t x0,int16_t y0,int16_t x1,int16_t y1,uint16_t color){
    int dx=abs(x1-x0), sx=x0<x1?1:-1; int dy=-abs(y1-y0), sy=y0<y1?1:-1; int err=dx+dy;
    for(;;){ rawPixel(x0,y0,color); if(x0==x1&&y0==y1) break; int e2=2*err; if(e2>=dy){err+=dy;x0+=sx;} if(e2<=dx){err+=dx;y0+=sy;} }
}
void Arduino_GFX::drawRect(int16_t x,int16_t y,int16_t w,int16_t h,uint16_t color){ drawFastHLine(x,y,w,color); drawFastHLine(x,y+h-1,w,color); drawFastVLine(x,y,h,color); drawFastVLine(x+w-1,y,h,color); }
void Arduino_GFX::fillRect(int16_t x,int16_t y,int16_t w,int16_t h,uint16_t color){
    int16_t x0=x<0?0:x, y0=y<0?0:y; int16_t x1=std::min<int16_t>(x+w,_w), y1=std::min<int16_t>(y+h,_h);
    for(int16_t yy=y0; yy<y1; yy++) for(int16_t xx=x0; xx<x1; xx++) fb[yy*_w+xx]=color;
}
static void circleHelper(Arduino_GFX* g,int16_t x0,int16_t y0,int16_t r,uint8_t corners,uint16_t color,bool fill){
    int16_t f=1-r, ddF_x=1, ddF_y=-2*r, x=0, y=r;
    auto span=[&](int16_t cx,int16_t cy,int16_t len){ if(fill) g->fillRect(cx,cy,len,1,color); else { g->drawPixel(cx,cy,color); g->drawPixel(cx+len-1,cy,color);} };
    while(x<y){ if(f>=0){ y--; ddF_y+=2; f+=ddF_y; } x++; ddF_x+=2; f+=ddF_x;
        if(corners&0x1){ span(x0-x,y0-y,2*x+1); span(x0-x,y0+y,2*x+1); }
        if(corners&0x2){ span(x0-y,y0-x,2*y+1); span(x0-y,y0+x,2*y+1); } }
}
void Arduino_GFX::drawCircle(int16_t x0,int16_t y0,int16_t r,uint16_t color){ int16_t f=1-r,ddF_x=1,ddF_y=-2*r,x=0,y=r; rawPixel(x0,y0+r,color);rawPixel(x0,y0-r,color);rawPixel(x0+r,y0,color);rawPixel(x0-r,y0,color); while(x<y){ if(f>=0){y--;ddF_y+=2;f+=ddF_y;} x++;ddF_x+=2;f+=ddF_x; rawPixel(x0+x,y0+y,color);rawPixel(x0-x,y0+y,color);rawPixel(x0+x,y0-y,color);rawPixel(x0-x,y0-y,color); rawPixel(x0+y,y0+x,color);rawPixel(x0-y,y0+x,color);rawPixel(x0+y,y0-x,color);rawPixel(x0-y,y0-x,color);} }
void Arduino_GFX::fillCircle(int16_t x0,int16_t y0,int16_t r,uint16_t color){ drawFastVLine(x0,y0-r,2*r+1,color); int16_t f=1-r,ddF_x=1,ddF_y=-2*r,x=0,y=r; while(x<y){ if(f>=0){y--;ddF_y+=2;f+=ddF_y;} x++;ddF_x+=2;f+=ddF_x; drawFastVLine(x0+x,y0-y,2*y+1,color); drawFastVLine(x0-x,y0-y,2*y+1,color); drawFastVLine(x0+y,y0-x,2*x+1,color); drawFastVLine(x0-y,y0-x,2*x+1,color);} }
void Arduino_GFX::drawRoundRect(int16_t x,int16_t y,int16_t w,int16_t h,int16_t r,uint16_t color){ drawFastHLine(x+r,y,w-2*r,color); drawFastHLine(x+r,y+h-1,w-2*r,color); drawFastVLine(x,y+r,h-2*r,color); drawFastVLine(x+w-1,y+r,h-2*r,color); /* corners simplified */ int16_t f=1-r,ddF_x=1,ddF_y=-2*r,xx=0,yy=r; while(xx<yy){ if(f>=0){yy--;ddF_y+=2;f+=ddF_y;} xx++;ddF_x+=2;f+=ddF_x; rawPixel(x+r-xx,y+r-yy,color); rawPixel(x+r-yy,y+r-xx,color); rawPixel(x+w-r-1+xx,y+r-yy,color); rawPixel(x+w-r-1+yy,y+r-xx,color); rawPixel(x+w-r-1+xx,y+h-r-1+yy,color); rawPixel(x+w-r-1+yy,y+h-r-1+xx,color); rawPixel(x+r-xx,y+h-r-1+yy,color); rawPixel(x+r-yy,y+h-r-1+xx,color);} }
void Arduino_GFX::fillRoundRect(int16_t x,int16_t y,int16_t w,int16_t h,int16_t r,uint16_t color){ fillRect(x+r,y,w-2*r,h,color); int16_t f=1-r,ddF_x=1,ddF_y=-2*r,xx=0,yy=r; int16_t delta=h-2*r-1; while(xx<yy){ if(f>=0){yy--;ddF_y+=2;f+=ddF_y; delta-=2;} xx++;ddF_x+=2;f+=ddF_x; drawFastVLine(x+r-xx,y+r-yy,2*yy+1+delta,color); drawFastVLine(x+w-r-1+xx,y+r-yy,2*yy+1+delta,color); drawFastVLine(x+r-yy,y+r-xx,2*xx+1+delta,color); drawFastVLine(x+w-r-1+yy,y+r-xx,2*xx+1+delta,color);} }
void Arduino_GFX::drawEllipse(int16_t x0,int16_t y0,int16_t rx,int16_t ry,uint16_t color){ /* simple midpoint */ long x=-rx,y=0,e2=ry,dx=(1+2*x)*e2*e2,dy=x*x,err=dx+dy; do{ rawPixel(x0-x,y0+y,color); rawPixel(x0+x,y0+y,color); rawPixel(x0+x,y0-y,color); rawPixel(x0-x,y0-y,color); e2=2*err; if(e2>=dx){x++; err+=dx+=2*(long)ry*ry;} if(e2<=dy){y++; err+=dy+=2*(long)rx*rx;} } while(x<=0); while(y++<ry){ rawPixel(x0,y0+y,color); rawPixel(x0,y0-y,color);} }
void Arduino_GFX::fillEllipse(int16_t x0,int16_t y0,int16_t rx,int16_t ry,uint16_t color){ for(int16_t y=-ry;y<=ry;y++){ int16_t dx=(int16_t)(rx*sqrt(1.0-(double)y*y/((double)ry*ry))); drawFastHLine(x0-dx,y0+y,2*dx+1,color);} }
static void swap16(int16_t &a,int16_t &b){ int16_t t=a;a=b;b=t; }
void Arduino_GFX::fillTriangle(int16_t x0,int16_t y0,int16_t x1,int16_t y1,int16_t x2,int16_t y2,uint16_t color){
    if(y0>y1){swap16(y0,y1);swap16(x0,x1);} if(y1>y2){swap16(y2,y1);swap16(x2,x1);} if(y0>y1){swap16(y0,y1);swap16(x0,x1);} 
    if(y0==y2){ int16_t a=x0,b=x0; if(x1<a)a=x1; if(x2<a)a=x2; if(x1>b)b=x1; if(x2>b)b=x2; drawFastHLine(a,y0,b-a+1,color); return; }
    int16_t dx01=x1-x0,dy01=y1-y0,dx02=x2-x0,dy02=y2-y0,dx12=x2-x1,dy12=y2-y1; long sa=0,sb=0; int16_t last=y1==y2?y1:y1-1;
    for(int16_t y=y0;y<=last;y++){ int16_t a=x0+sa/dy01; int16_t b=x0+sb/dy02; sa+=dx01; sb+=dx02; if(a>b)swap16(a,b); drawFastHLine(a,y,b-a+1,color);} sa=(long)dx12*(last+1-y1); sb=(long)dx02*(last+1-y0);
    for(int16_t y=last+1;y<=y2;y++){ int16_t a=x1+sa/dy12; int16_t b=x0+sb/dy02; sa+=dx12; sb+=dx02; if(a>b)swap16(a,b); drawFastHLine(a,y,b-a+1,color);} }

void Arduino_GFX::drawChar(int16_t x,int16_t y,unsigned char c,uint16_t color,uint16_t bg,uint8_t size){
    if(c<32||c>126) c='?'; const uint8_t *glyph = font5x7 + (c-32)*5;
    for(int8_t i=0;i<5;i++){ uint8_t line=glyph[i]; for(int8_t j=0;j<7;j++){ if(line&1){ if(size==1) rawPixel(x+i,y+j,color); else fillRect(x+i*size,y+j*size,size,size,color);} else if(textbg){ if(size==1) rawPixel(x+i,y+j,bg); else fillRect(x+i*size,y+j*size,size,size,bg);} line>>=1; } }
    if(textbg){ if(size==1) drawFastVLine(x+5,y,7,bg); else fillRect(x+5*size,y,size,7*size,bg); }
}
void Arduino_GFX::print(const char *s){ if(!s) return; while(*s){ char c=*s++; if(c=='\n'){ cursor_x=0; cursor_y += 8*textsize; continue; } drawChar(cursor_x,cursor_y,c,textcolor,textbgcolor,textsize); cursor_x += 6*textsize; } }
void Arduino_GFX::print(const String &s){ print(s.c_str()); }
void Arduino_GFX::print(int v){ char b[16]; snprintf(b,sizeof(b),"%d",v); print(b); }
void Arduino_GFX::print(unsigned int v){ char b[16]; snprintf(b,sizeof(b),"%u",v); print(b); }
void Arduino_GFX::print(long v){ char b[24]; snprintf(b,sizeof(b),"%ld",v); print(b); }
void Arduino_GFX::print(unsigned long v){ char b[24]; snprintf(b,sizeof(b),"%lu",v); print(b); }
void Arduino_GFX::println(const char *s){ print(s); cursor_x=0; cursor_y+=8*textsize; }
void Arduino_GFX::println(int v){ print(v); cursor_x=0; cursor_y+=8*textsize; }
void Arduino_GFX::println(unsigned long v){ print(v); cursor_x=0; cursor_y+=8*textsize; }
void Arduino_GFX::getTextBounds(const char *str,int16_t x,int16_t y,int16_t *x1,int16_t *y1,uint16_t *w,uint16_t *h){ if(x1)*x1=x; if(y1)*y1=y; size_t len=str?strlen(str):0; if(w)*w=(uint16_t)(len*6*textsize); if(h)*h=(uint16_t)(7*textsize); }
