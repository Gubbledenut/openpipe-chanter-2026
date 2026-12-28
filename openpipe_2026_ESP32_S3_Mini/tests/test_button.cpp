#include "../FunctionButton.h"
#include <cassert>
int main(){
  using B=FunctionButton;
  B b;
  auto idle=[&](bool down,uint32_t t){assert(b.poll(down,t)==B::Idle);};
  idle(true,0);idle(true,2100);idle(false,2200);idle(false,2220);
  idle(true,2300);idle(false,2304);idle(false,2400);
  idle(true,2500);idle(true,2520);idle(false,2550);idle(false,2570);
  idle(false,2849);assert(b.poll(false,2850)==B::Single);
  idle(true,3000);idle(true,3020);idle(false,3050);idle(false,3070);
  idle(true,3200);idle(true,3220);idle(false,3300);
  assert(b.poll(false,3320)==B::Double);idle(false,3700);
  idle(true,3800);idle(true,3820);idle(false,3850);idle(false,3870);
  idle(true,4000);idle(true,4020);idle(true,5999);
  assert(b.poll(true,6000)==B::Hold);idle(true,8500);
  idle(false,8600);idle(false,8620);idle(false,9200);
  idle(true,0xfffffff0);idle(true,5);idle(false,40);idle(false,65);
  assert(b.poll(false,340)==B::Single);
}
