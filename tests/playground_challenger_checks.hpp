#pragma once
#include "PlaygroundBank.hpp"
#include <cstdlib>
#include <iostream>
namespace challenger_checks {
inline void require(bool ok,const char* msg){if(!ok){std::cerr<<"FAIL: "<<msg<<'\n';std::exit(1);}}
inline void run(){
 using namespace skelly::playground;
 require(fromLegacySlot(0)==0&&fromLegacySlot(1)==0&&toLegacySlot(0)==2,"retired slot migration");
 for(int mode=0;mode<modeCount;++mode)require(fromLegacySlot(toLegacySlot(mode))==mode,"legacy mapping");
 require(!graphEditsSupported(1)&&!graphEditsSupported(2)&&graphEditsSupported(0),"edit routing");
 for(int fs:{44100,48000,96000,192000}){
  skelly::TransferAir air;air.prepare(fs,2);
  for(int i=0;i<fs/10;++i){float d[2]{.3f,-.21f},w[2]{.1f,-.07f};air.process(d,w,2,fs/220.,true,0.,.8);require(w[0]==.1f&&w[1]==-.07f,"air dry anchor");}
  air.reset();for(int i=0;i<fs/10;++i){float v=float(.15*std::sin(i*.7));float d[2]{v,-.7f*v},w[2]{.5f*v,-.35f*v};air.process(d,w,2,fs/220.,true,1.,.8);require(std::isfinite(w[0])&&std::abs(w[1]+.7f*w[0])<1.e-6f&&std::abs(w[0])<1.,"air stereo/headroom");}
 }
 std::cout<<"PASS: retired mapping and transferred air guard\n";
}
}
