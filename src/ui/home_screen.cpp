#include "home_screen.h"
namespace{constexpr uint16_t B=0,W=0xFFFF,M=0x7BEF,A=0x07FF,P=0x2104,L=0x4208;}
void HomeScreen::onDraw(DisplayManager& d){
 if(!d.isReady())return;d.clear(B);d.drawText(14,10,"VANTERION OS",W,B,2);d.drawText(14,36,"Applications",A,B,1);
 const char* n[4]={"CALCULATOR","SETTINGS","FILE MANAGER","TOUCH SETUP"};const char* s[4]={"Basic arithmetic","Sound and network","microSD media","Calibrate screen"};
 for(uint8_t i=0;i<4;++i){int16_t x=12+(i%2)*152,y=58+(i/2)*72;d.fillRect(x,y,142,62,P);d.drawRect(x,y,142,62,L);d.drawText(x+9,y+13,n[i],W,P,1);d.drawText(x+9,y+36,s[i],M,P,1);}
 d.drawText(14,211,"Tap an app to open",M,B,1);d.drawText(14,228,"0.3.0-dev",M,B,1);
}
void HomeScreen::onTouch(DisplayManager&,const TouchPoint& p){
 if(p.x<12||p.x>306||p.y<58||p.y>192)return;uint8_t c=(p.x-12)/152,r=(p.y-58)/72;if(c>1||r>1)return;
 uint8_t i=r*2+c;requested_=i==0?AppId::Calculator:i==1?AppId::Settings:i==2?AppId::Files:AppId::TouchCalibration;
}
