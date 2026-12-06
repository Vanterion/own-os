#pragma once
#include <Arduino.h>
struct TouchPoint { bool pressed=false; uint16_t x=0,y=0,rawX=0,rawY=0; };
class TouchDriver { public: virtual ~TouchDriver()=default; virtual bool begin(uint16_t,uint16_t)=0; virtual TouchPoint read()=0; };
