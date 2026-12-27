#include <cassert>
#include <initializer_list>
#include <BreathControl.h>
#include <PlayingGate.h>
#include "../../libraries/OPENPIPE2026/src/Fingerings.h"
#include "../../libraries/OPENPIPE2026/src/FingeringMatch.h"

int main() {
  assert(!playingGate(true, false, false, true));
  assert(playingGate(true, true, true, false));
  assert(playingGate(true, true, false, false));
  assert(!playingGate(false, true, true, false));
  assert(playingGate(false, false, true, true));
  assert(playingGate(false, false, false, false));
  for (uint8_t preset = 0; preset < TOTAL_FINGERINGS; ++preset) {
    for (unsigned touch = 0; touch < 2048; ++touch) {
      const auto note = openPipeNoteForTouch(fingerings[preset].table, touch);
      const bool touchOn = touch & (1u << 10);
      const bool useOn = FINGERING_USES_ON_SENSOR[preset];
      assert((playingGate(true, false, useOn, touchOn) ? note : 0xff) == 0xff);
      assert((playingGate(true, true, useOn, touchOn) ? note : 0xff) == note);
      assert(playingGate(false, false, useOn, touchOn) == (!useOn || touchOn));
    }
  }
  for (auto preset : {FINGERING_OHMI_HIGHLAND, FINGERING_CORNEMUSE_DU_CENTRE_16_POUCES}) {
    bool selectsNote = false;
    for (unsigned touch = 0; touch < 1024; ++touch) {
      const auto open = openPipeNoteForTouch(fingerings[preset].table, touch);
      const auto touched = openPipeNoteForTouch(fingerings[preset].table, touch | (1u << 10));
      if (open != touched && open != 0xff && touched != 0xff) selectsNote = true;
    }
    assert(selectsNote);
  }
  BreathControl breath;
  for (int i = 0; i < 31; ++i) breath.update(120);
  assert(!breath.ready() && !breath.on() && breath.expression() == 0);
  breath.update(120);
  assert(breath.ready() && breath.valid() && !breath.on());
  for (int i = 0; i < 20; ++i) breath.update(200);
  assert(breath.on() && breath.expression() > 0);
  for (int i = 0; i < 30; ++i) breath.update(140);
  assert(breath.on());
  for (int i = 0; i < 30; ++i) breath.update(900);
  assert(breath.on() && breath.expression() == 127);
  for (int i = 0; i < 40; ++i) breath.update(120);
  assert(!breath.on() && breath.expression() == 0);
  breath.reset();
  for (int i = 0; i < 40; ++i) breath.update(0);
  assert(breath.ready() && !breath.valid() && !breath.on() && breath.expression() == 0);
  for (int i = 0; i < 40; ++i) breath.update(1000);
  assert(!breath.on() && breath.expression() == 0);
  BreathControl xgz{2};
  for (int i = 0; i < 32; ++i) xgz.update(300);
  assert(xgz.valid() && !xgz.on());
  breath.reset();
  for (int i = 0; i < 32; ++i) breath.update(120);
  for (int i = 0; i < 40; ++i) {
    breath.update(390);
    xgz.update(780);
  }
  const int difference = int(xgz.expression()) - breath.expression();
  assert(xgz.on() && breath.on() && difference >= -1 && difference <= 1);
  for (int i = 0; i < 40; ++i) xgz.update(2700);
  assert(xgz.expression() == 127);
  for (int i = 0; i < 40; ++i) xgz.update(300);
  assert(!xgz.on() && xgz.expression() == 0);
  assert(xgz.onset()==44 && xgz.full()==889);
  assert(!xgz.setRange(0,250) && !xgz.setRange(200,200) && !xgz.setRange(200,2501));
  assert(xgz.setRange(15,100));
  for(int i=0;i<32;i++) xgz.update(330);
  assert(xgz.on() && xgz.level()>15 && xgz.expression()<127);
  for(int i=0;i<32;i++) xgz.update(410);
  assert(xgz.expression()==127);
  xgz.reset();
  assert(xgz.full()==100 && xgz.level()==0 && !xgz.on());
  for (int idle : {0, 120, 2700}) {
    xgz.reset();
    for (int i = 0; i < 32; ++i) xgz.update(idle);
    assert(!xgz.valid() && !xgz.on());
  }
}
