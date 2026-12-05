#pragma once
#include <stdint.h>
typedef enum { WL_IDLE_STATUS=0, WL_CONNECTED=3, WL_DISCONNECTED=6 } wl_status_t;
class WiFiClass {
public:
    int status() { return WL_DISCONNECTED; }
    bool begin(const char*, const char*) { return false; }
    void disconnect(bool=false) {}
    bool mode(int) { return false; }
    int RSSI() { return -100; }
    void setSleep(bool) {}
};
static WiFiClass WiFi;
#define WIFI_STA 1
#define WIFI_OFF 0
