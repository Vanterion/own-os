#include "home_screen.h"
namespace{constexpr uint16_t B=0,W=0xFFFF,M=0x7BEF,A=0x07FF,P=0x2104,L=0x4208;}
void HomeScreen::onDraw(DisplayManager& d){
 if(!d.isReady())return;d.clear(B);d.drawText(14,10,"VANTERION OS",W,B,2);d.drawText(14,36,"Applications",A,B,1);
 const char* n[4]={"CALCULATOR","SETTINGS","FILE MANAGER","TOUCH SETUP"};const char* s[4]={"Basic arithmetic","Sound and network","microSD media","Calibrate screen"};
 for(uint8_t i=0;i<4;++i){int16_t x=12+(i%2)*152,y=56+(i/2)*66;d.fillRect(x,y,142,58,P);d.drawRect(x,y,142,58,L);d.drawText(x+9,y+11,n[i],W,P,1);d.drawText(x+9,y+34,s[i],M,P,1);}
 d.fillRect(12,190,296,40,P);d.drawRect(12,190,296,40,L);d.drawText(22,197,"MEDIA PLAYER",W,P,1);d.drawText(22,213,"Web stream / speaker controls",M,P,1);
}
void HomeScreen::onTouch(DisplayManager&,const TouchPoint& p){
 if(p.y>=190&&p.y<=230&&p.x>=12&&p.x<=308){requested_=AppId::MediaPlayer;return;}
 if(p.x<12||p.x>306||p.y<56||p.y>180)return;uint8_t c=(p.x-12)/152,r=(p.y-56)/66;if(c>1||r>1)return;uint8_t i=r*2+c;
 requested_=i==0?AppId::Calculator:i==1?AppId::Settings:i==2?AppId::Files:AppId::TouchCalibration;
}