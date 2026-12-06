#pragma once
#include "screen.h"
#include "../audio/audio_manager.h"
#include "../network/web_config_service.h"
class SettingsScreen:public Screen{
 public:SettingsScreen(AudioManager& a,WebConfigService& w):audio_(a),web_(w){}
 void onDraw(DisplayManager&)override;void onTouch(DisplayManager&,const TouchPoint&)override;
 bool backRequested()const{return back_;}void clearBackRequest(){back_=false;}
 private:AudioManager& audio_;WebConfigService& web_;bool back_=false;
};