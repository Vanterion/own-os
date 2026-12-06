#pragma once
#include "screen.h"
#include "../network/web_config_service.h"
class FileManagerScreen:public Screen{
 public:explicit FileManagerScreen(WebConfigService& w):web_(w){}
 void onEnter(DisplayManager&)override;void onDraw(DisplayManager&)override;void onTouch(DisplayManager&,const TouchPoint&)override;
 bool backRequested()const{return back_;}void clearBackRequest(){back_=false;}
 private:WebConfigService& web_;bool back_=false;String names_[5];String status_;uint8_t count_=0;void refresh();
};