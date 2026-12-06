#include "xpt2046_driver.h"
XPT2046Driver::XPT2046Driver(){}
bool XPT2046Driver::begin(uint16_t w,uint16_t h){
 width_=w;height_=h;pinMode(kSck,OUTPUT);pinMode(kMosi,OUTPUT);pinMode(kMiso,INPUT);pinMode(kCs,OUTPUT);
 // GPIO36 is input-only and has no internal pull-up on classic ESP32.
 pinMode(kIrq,INPUT);digitalWrite(kSck,LOW);digitalWrite(kMosi,LOW);digitalWrite(kCs,HIGH);ready_=w>0&&h>0;return ready_;
}
uint16_t XPT2046Driver::readRaw(uint8_t command){
 digitalWrite(kCs,LOW);for(int8_t b=7;b>=0;--b){digitalWrite(kSck,LOW);digitalWrite(kMosi,(command>>b)&1);delayMicroseconds(2);digitalWrite(kSck,HIGH);delayMicroseconds(2);}
 uint16_t v=0;for(uint8_t b=0;b<16;++b){digitalWrite(kSck,LOW);delayMicroseconds(2);digitalWrite(kSck,HIGH);delayMicroseconds(2);v=(v<<1)|(digitalRead(kMiso)?1:0);}
 digitalWrite(kSck,LOW);digitalWrite(kCs,HIGH);return (v>>3)&0x0FFF;
}
uint16_t XPT2046Driver::mapRaw(uint16_t v,uint16_t lo,uint16_t hi,uint16_t out,bool inv)const{
 if(hi<=lo)return 0;v=constrain(v,lo,hi);uint32_t m=(uint32_t(v-lo)*out)/(hi-lo);if(inv)m=out-m;return (uint16_t)m;
}
void XPT2046Driver::setCalibration(uint16_t x0,uint16_t x1,uint16_t y0,uint16_t y1){if(x1>x0+100&&y1>y0+100){minX_=x0;maxX_=x1;minY_=y0;maxY_=y1;}}
TouchPoint XPT2046Driver::read(){
 TouchPoint p;if(!ready_||digitalRead(kIrq)!=LOW)return p;uint32_t sx=0,sy=0;
 for(uint8_t i=0;i<5;++i){sy+=readRaw(0xD0);sx+=readRaw(0x90);}
 p.rawX=sx/5;p.rawY=sy/5;p.pressed=true;p.x=mapRaw(p.rawX,minX_,maxX_,width_-1,false);p.y=mapRaw(p.rawY,minY_,maxY_,height_-1,true);return p;
}
