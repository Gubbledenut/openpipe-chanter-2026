#include <cassert>
#include "../BreathControl.h"

int main() {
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
}
