#include "touch_calibration_screen.h"
namespace{constexpr uint16_t B=0,W=0xFFFF,M=0x7BEF,A=0x07FF;}
void TouchCalibrationScreen::onEnter(DisplayManager&){reset();back_=false;}
void TouchCalibrationScreen::onDraw(DisplayManager& d){
 d.clear(B);d.drawText(12,10,"TOUCH CALIBRATION",W,B,2);d.drawText(12,42,"BACK",A,B,1);
 if(complete_){d.drawText(20,100,"Calibration captured",A,B,2);d.drawText(20,135,"Settings saved",W,B,1);return;}
 int16_t x=(count_==0||count_==3)?18:302,y=count_<2?68:218;d.drawRect(x-9,y-9,18,18,A);d.drawRect(x-2,y-2,4,4,W);
 char t[32];snprintf(t,sizeof(t),"Touch target %u of 4",count_+1);d.drawText(12,112,t,W,B,1);d.drawText(12,136,"Tap the crosshair",M,B,1);
}
void TouchCalibrationScreen::onTouch(DisplayManager&,const TouchPoint& p){
 if(p.y<55&&p.x<90){back_=true;return;}if(complete_||!p.rawX||!p.rawY)return;
 xs_[count_]=p.rawX;ys_[count_]=p.rawY;if(++count_==4){
 minX_=maxX_=xs_[0];minY_=maxY_=ys_[0];
 for(uint8_t i=1;i<4;++i){minX_=min(minX_,xs_[i]);maxX_=max(maxX_,xs_[i]);minY_=min(minY_,ys_[i]);maxY_=max(maxY_,ys_[i]);}
 complete_=maxX_>minX_+100&&maxY_>minY_+100;if(!complete_)count_=0;
 }
}