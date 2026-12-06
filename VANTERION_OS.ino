#include "src/system/system_manager.h"
#include "src/display/display_manager.h"
#include "src/display/ili9341_driver.h"
#include "src/input/xpt2046_driver.h"
#include "src/ui/boot_screen.h"
#include "src/ui/home_screen.h"
#include "src/ui/calculator_screen.h"
#include "src/ui/settings_screen.h"
#include "src/ui/file_manager_screen.h"
#include "src/ui/media_player_screen.h"
#include "src/ui/touch_calibration_screen.h"
#include "src/ui/application_manager.h"
#include "src/ui/screen_manager.h"
#include "src/network/web_config_service.h"
#include "src/audio/audio_manager.h"

namespace {
constexpr uint32_t kBootScreenDurationMs=1800;
constexpr uint32_t kTouchDebounceMs=180;
SystemManager systemManager;
ILI9341Driver displayDriver;
XPT2046Driver touchDriver;
DisplayManager displayManager;
ScreenManager screenManager(displayManager);
ApplicationManager applicationManager(screenManager);
AudioManager audioManager(systemManager.storage());
WebConfigService webConfigService(systemManager.storage(),audioManager);
BootScreen bootScreen("0.3.0-dev");
HomeScreen homeScreen;
CalculatorScreen calculatorScreen;
SettingsScreen settingsScreen(audioManager,webConfigService);
FileManagerScreen fileManagerScreen(webConfigService);
MediaPlayerScreen mediaPlayerScreen(audioManager);
TouchCalibrationScreen calibrationScreen;
uint32_t bootScreenStartedAt=0,lastTouchAt=0;
bool displayReady=false,touchReady=false,previousTouchPressed=false,calibrationSaved=false;
}

void setup(){
 Serial.begin(115200);delay(200);
 const bool coreReady=systemManager.begin();
 if(!audioManager.begin())Serial.println("[AUDIO] Audio output unavailable.");
 if(!webConfigService.begin())Serial.println("[WEB] Configuration portal unavailable.");
 if(!coreReady)Serial.println("[SYSTEM] Warning: one or more services are unavailable.");
 if(!displayManager.attach(displayDriver)){Serial.println("[DISPLAY] Failed to attach driver.");return;}
 displayReady=displayManager.begin(1);
 if(!displayReady){Serial.println("[DISPLAY] Initialization failed.");return;}
 Serial.printf("[DISPLAY] Ready: %u x %u\n",displayManager.width(),displayManager.height());
 touchReady=touchDriver.begin(displayManager.width(),displayManager.height());
 if(systemManager.storage().isReady()){
  touchDriver.setCalibration(
   systemManager.storage().getUInt("tminx",250),systemManager.storage().getUInt("tmaxx",3850),
   systemManager.storage().getUInt("tminy",250),systemManager.storage().getUInt("tmaxy",3850));
 }
 Serial.println(touchReady?"[INPUT] XPT2046 ready.":"[INPUT] Touch unavailable.");
 applicationManager.registerApp(AppId::Calculator,calculatorScreen);
 applicationManager.registerApp(AppId::Settings,settingsScreen);
 applicationManager.registerApp(AppId::Files,fileManagerScreen);
 applicationManager.registerApp(AppId::MediaPlayer,mediaPlayerScreen);
 applicationManager.registerApp(AppId::TouchCalibration,calibrationScreen);
 if(screenManager.setScreen(bootScreen))bootScreenStartedAt=millis();
}

void loop(){
 systemManager.update();webConfigService.update();audioManager.update();
 if(displayReady){
  screenManager.update();
  if(touchReady){
   TouchPoint p=touchDriver.read();
   if(p.pressed&&!previousTouchPressed&&millis()-lastTouchAt>=kTouchDebounceMs){
    lastTouchAt=millis();Serial.printf("[INPUT] x=%u y=%u raw=%u,%u\n",p.x,p.y,p.rawX,p.rawY);
    screenManager.handleTouch(p);
    if(screenManager.currentScreen()==&homeScreen&&homeScreen.requestedApp()!=AppId::None){
     AppId id=homeScreen.requestedApp();homeScreen.clearRequest();calibrationSaved=false;applicationManager.launch(id);
    }else if(screenManager.currentScreen()==&calculatorScreen&&calculatorScreen.backRequested()){
     calculatorScreen.clearBackRequest();applicationManager.goHome(homeScreen);
    }else if(screenManager.currentScreen()==&settingsScreen&&settingsScreen.backRequested()){
     settingsScreen.clearBackRequest();applicationManager.goHome(homeScreen);
    }else if(screenManager.currentScreen()==&fileManagerScreen&&fileManagerScreen.backRequested()){
     fileManagerScreen.clearBackRequest();applicationManager.goHome(homeScreen);
    }else if(screenManager.currentScreen()==&mediaPlayerScreen&&mediaPlayerScreen.backRequested()){
     mediaPlayerScreen.clearBackRequest();applicationManager.goHome(homeScreen);
    }else if(screenManager.currentScreen()==&calibrationScreen){
     if(calibrationScreen.complete()&&!calibrationSaved){
      touchDriver.setCalibration(calibrationScreen.minX(),calibrationScreen.maxX(),calibrationScreen.minY(),calibrationScreen.maxY());
      systemManager.storage().putUInt("tminx",calibrationScreen.minX());
      systemManager.storage().putUInt("tmaxx",calibrationScreen.maxX());
      systemManager.storage().putUInt("tminy",calibrationScreen.minY());
      systemManager.storage().putUInt("tmaxy",calibrationScreen.maxY());
      calibrationSaved=true;Serial.println("[INPUT] Touch calibration saved.");
     }
     if(calibrationScreen.backRequested()){calibrationScreen.clearBackRequest();applicationManager.goHome(homeScreen);}
    }
   }
   previousTouchPressed=p.pressed;
  }
  if(screenManager.currentScreen()==&bootScreen&&millis()-bootScreenStartedAt>=kBootScreenDurationMs){
   screenManager.setScreen(homeScreen);Serial.println("[UI] Home screen shown.");
  }
 }
 delay(1);
}
