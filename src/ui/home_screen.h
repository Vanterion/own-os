#pragma once
#include "screen.h"
#include "app_id.h"
class HomeScreen:public Screen{
 public:void onDraw(DisplayManager&)override;void onTouch(DisplayManager&,const TouchPoint&)override;
 AppId requestedApp()const{return requested_;}void clearRequest(){requested_=AppId::None;}
 private:AppId requested_=AppId::None;
};
