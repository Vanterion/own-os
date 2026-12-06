#pragma once
#include "screen.h"
class TouchCalibrationScreen:public Screen{
 public:void onEnter(DisplayManager&)override;void onDraw(DisplayManager&)override;void onTouch(DisplayManager&,const TouchPoint&)override;
 bool complete()const{return complete_;}void reset(){count_=0;complete_=false;}
 uint16_t minX()const{return minX_;}uint16_t maxX()const{return maxX_;}uint16_t minY()const{return minY_;}uint16_t maxY()const{return maxY_;}
 bool backRequested()const{return back_;}void clearBackRequest(){back_=false;}
 private:uint16_t xs_[4]={},ys_[4]={};uint8_t count_=0;uint16_t minX_=250,maxX_=3850,minY_=250,maxY_=3850;bool complete_=false,back_=false;
};