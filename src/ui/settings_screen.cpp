#include "settings_screen.h"
namespace{constexpr uint16_t B=0,W=0xFFFF,M=0x7BEF,A=0x07FF,P=0x2104;}
void SettingsScreen::onDraw(DisplayManager& d){
 d.clear(B);d.drawText(12,10,"SYSTEM SETTINGS",W,B,2);d.drawText(12,42,"BACK",A,B,1);
 d.fillRect(10,66,300,55,P);d.drawText(20,76,audio_.isEnabled()?"SOUND: ON":"SOUND: OFF",W,P,1);d.drawText(20,99,"Tap to toggle sound",M,P,1);
 d.fillRect(10,130,300,55,P);d.drawText(20,140,"VOLUME",W,P,1);char v[28];snprintf(v,sizeof(v),"%u%%   (-)       (+)",audio_.volume());d.drawText(20,163,v,A,P,1);
 d.drawText(12,202,"Wi-Fi setup portal",M,B,1);d.drawText(12,220,web_.accessPointName().c_str(),A,B,1);
}
void SettingsScreen::onTouch(DisplayManager&,const TouchPoint& p){
 if(p.y<58&&p.x<90){back_=true;return;}if(p.y>=66&&p.y<=121){audio_.setEnabled(!audio_.isEnabled());return;}
 if(p.y>=130&&p.y<=190){uint8_t v=audio_.volume();audio_.setVolume(p.x<160?(v>10?v-10:0):(v<90?v+10:100));}
}