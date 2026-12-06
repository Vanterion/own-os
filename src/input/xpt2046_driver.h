#pragma once
#include <Arduino.h>
#include "touch_driver.h"
class XPT2046Driver:public TouchDriver{
 public:
  XPT2046Driver();bool begin(uint16_t,uint16_t)override;TouchPoint read()override;
  void setCalibration(uint16_t,uint16_t,uint16_t,uint16_t);
 private:
  static constexpr int8_t kSck=25,kMiso=39,kMosi=32,kCs=33,kIrq=36;
  uint16_t width_=320,height_=240,minX_=250,maxX_=3850,minY_=250,maxY_=3850;bool ready_=false;
  uint16_t readRaw(uint8_t);uint16_t mapRaw(uint16_t,uint16_t,uint16_t,uint16_t,bool)const;
};
