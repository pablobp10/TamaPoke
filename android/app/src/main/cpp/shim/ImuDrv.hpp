#pragma once
#include <stdint.h>
class ImuDrv { public: bool begin(void*,int=0){return false;} };
class SensorQMI8658 {
public:
    bool begin(void*,int=0,int=0){return false;}
    void configAccelerometer(int,int,int){ }
    void configGyroscope(int,int,int){ }
    void enableAccelerometer(){ }
    void enableGyroscope(){ }
    bool readAccelerometer(float*,float*,float*){return false;}
    void setFifoControl(int){ }
    int getFifoStatus(){ return 0; }
};
