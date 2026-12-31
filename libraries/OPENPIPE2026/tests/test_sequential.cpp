#include <cassert>
#include "../src/Fingerings.h"
#include "../src/FingeringMatch.h"

int main() {
  for (unsigned raw=0; raw<4096; ++raw) {
    unsigned normal=0, highland=0;
    const unsigned bits[]={7,6,5,4,3,2,1,0,10};
    const unsigned four[]={7,3,2,1,10};
    for(int i=0;i<9;++i)if(raw&(1<<i))normal|=1<<bits[i];
    for(int i=0;i<5;++i)if(raw&(1<<i))highland|=1<<four[i];
    assert(openPipeSequentialMask(raw,false)==normal);
    assert(openPipeSequentialMask(raw,true)==highland);
  }
  const auto *regular = fingerings[FINGERING_SINGLE_HOLE_RECORDER].table;
  assert(openPipeNoteForTouch(regular,255)==60);
  assert(openPipeNoteForTouch(single_hole_bell,1024+255)==59);
  assert(openPipeNoteForTouch(single_hole_bell,1024+254)==61);
  assert(openPipeNoteForTouch(single_hole_bell,1024+252)==63);
  for (unsigned i=0; i<256; ++i) {
    assert(openPipeNoteForTouch(single_hole_bell,i)==255);
    unsigned count=0;
    for(const auto *p=single_hole_bell+3;*p!=0xffffffffUL;p+=2)
      if (((i|1024)&(*p&65535))==((*p>>16)&32767))++count;
    assert(count<=1);
  }
}
