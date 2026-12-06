#include "file_manager_screen.h"
namespace{constexpr uint16_t B=0,W=0xFFFF,M=0x7BEF,A=0x07FF,P=0x2104;}
void FileManagerScreen::onEnter(DisplayManager&){refresh();}
void FileManagerScreen::refresh(){
 status_=web_.mediaStatusJson();String j=web_.mediaListJson(0,5);count_=0;int pos=0;
 while(count_<5){int at=j.indexOf("\\"name\\":\\"",pos);if(at<0)break;at+=8;int end=j.indexOf('"',at);if(end<0)break;names_[count_++]=j.substring(at,end);pos=end+1;}
}
void FileManagerScreen::onDraw(DisplayManager& d){
 d.clear(B);d.drawText(12,10,"FILE MANAGER",W,B,2);d.drawText(12,42,"BACK",A,B,1);d.drawText(12,65,"microSD / VANTERION MEDIA",M,B,1);
 if(status_.indexOf("\\"ready\\":true")<0){d.drawText(12,98,"microSD unavailable",0xF800,B,1);d.drawText(12,122,"Insert card and reopen",M,B,1);return;}
 if(!count_){d.drawText(12,104,"No media files found",M,B,1);return;}
 for(uint8_t i=0;i<count_;++i){int y=91+i*25;d.fillRect(10,y,300,22,P);d.drawText(18,y+7,names_[i].c_str(),W,P,1);}
 d.drawText(12,222,"Showing first 5 media files",M,B,1);
}
void FileManagerScreen::onTouch(DisplayManager&,const TouchPoint& p){if(p.y<58&&p.x<90)back_=true;else if(p.y<80)refresh();}