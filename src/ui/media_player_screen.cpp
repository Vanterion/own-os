#include "media_player_screen.h"
namespace{constexpr uint16_t B=0,W=0xFFFF,M=0x7BEF,A=0x07FF,P=0x2104,G=0x07E0,R=0xF800;}
void MediaPlayerScreen::onDraw(DisplayManager& d){draw(d,true);}
void MediaPlayerScreen::onUpdate(DisplayManager& d){draw(d,false);}
void MediaPlayerScreen::draw(DisplayManager& d,bool force){
 if(!d.isReady())return;const String state=audio_.playerState();const uint8_t volume=audio_.volume();
 if(!force&&state==lastDrawnState_&&volume==lastDrawnVolume_)return;lastDrawnState_=state;lastDrawnVolume_=volume;
 d.clear(B);d.drawText(12,10,"MEDIA PLAYER",W,B,2);d.drawText(12,42,"BACK",A,B,1);
 d.fillRect(12,68,296,52,P);d.drawText(22,78,"PLAYER STATUS",M,P,1);d.drawText(22,99,state.c_str(),audio_.isPlaying()?G:W,P,1);
 d.fillRect(12,134,140,48,P);d.drawRect(12,134,140,48,0x4208);d.fillRect(168,134,140,48,P);d.drawRect(168,134,140,48,0x4208);
 d.drawText(49,151,"PLAY",G,P,2);d.drawText(208,151,"STOP",R,P,2);
 char v[24];snprintf(v,sizeof(v),"VOLUME %u%%",volume);d.drawText(12,195,v,W,B,1);
 d.fillRect(12,214,88,22,P);d.fillRect(116,214,88,22,P);d.drawText(48,220,"-",W,P,1);d.drawText(152,220,"+",W,P,1);
}
void MediaPlayerScreen::onTouch(DisplayManager&,const TouchPoint& p){
 if(p.y<58&&p.x<90){back_=true;return;}
 if(p.y>=134&&p.y<=184){if(p.x<156)audio_.replayLastStream();else audio_.stopPlayback();return;}
 if(p.y>=210&&p.y<=240){uint8_t v=audio_.volume();if(p.x<108)audio_.setVolume(v>=10?v-10:0);else if(p.x>=112&&p.x<=220)audio_.setVolume(v<=90?v+10:100);}
}