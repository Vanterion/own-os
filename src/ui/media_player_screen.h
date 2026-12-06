#pragma once
#include "screen.h"
#include "../audio/audio_manager.h"
class MediaPlayerScreen : public Screen {
 public:
  explicit MediaPlayerScreen(AudioManager& audio) : audio_(audio) {}
  void onDraw(DisplayManager& display) override;
  void onUpdate(DisplayManager& display) override;
  void onTouch(DisplayManager& display,const TouchPoint& point) override;
  bool backRequested() const { return back_; }
  void clearBackRequest() { back_=false; }
 private:
  AudioManager& audio_; bool back_=false; String lastDrawnState_; uint8_t lastDrawnVolume_=255;
  void draw(DisplayManager& display,bool force);
};