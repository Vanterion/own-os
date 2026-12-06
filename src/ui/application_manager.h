#pragma once
#include "screen_manager.h"
#include "app_id.h"
class ApplicationManager {
 public:
  explicit ApplicationManager(ScreenManager& screens);
  bool registerApp(AppId id,Screen& screen);
  bool launch(AppId id);
  bool goHome(Screen& home);
  AppId activeApp()const{return active_;}
 private:
  struct Entry{AppId id;Screen* screen;};Entry entries_[8]={};uint8_t count_=0;ScreenManager& screens_;AppId active_=AppId::None;
};