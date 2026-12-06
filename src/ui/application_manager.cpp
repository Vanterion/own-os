#include "application_manager.h"
ApplicationManager::ApplicationManager(ScreenManager& s):screens_(s){}
bool ApplicationManager::registerApp(AppId id,Screen& screen){
 if(id==AppId::None||count_>=8)return false;
 for(uint8_t i=0;i<count_;++i)if(entries_[i].id==id)return false;
 entries_[count_++]={id,&screen};return true;
}
bool ApplicationManager::launch(AppId id){
 for(uint8_t i=0;i<count_;++i)if(entries_[i].id==id&&screens_.setScreen(*entries_[i].screen)){active_=id;return true;}
 return false;
}
bool ApplicationManager::goHome(Screen& home){if(!screens_.setScreen(home))return false;active_=AppId::None;return true;}