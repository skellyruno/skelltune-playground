#pragma once
#include "PlaygroundBank.hpp"
#include <cstdlib>
#include <iostream>
namespace challenger_checks {
inline void require(bool ok,const char* msg){if(!ok){std::cerr<<"FAIL: "<<msg<<'\n';std::exit(1);}}
inline void run(){
 using namespace skelly::playground;
 require(latencyNames.size()==5&&latencyHostLabels.size()==6&&latencyTargets.back()==5.&&interactiveLatencyProfile(5)==4&&interactiveLatencyProfile(0)==3,"retired latency migration");
 require(fromLegacySlot(0)==0&&fromLegacySlot(1)==0&&toLegacySlot(0)==2,"retired slot migration");
 for(int mode=0;mode<modeCount;++mode)require(fromLegacySlot(toLegacySlot(mode))==mode,"legacy mapping");
 require(!graphEditsSupported(1)&&!graphEditsSupported(2)&&graphEditsSupported(0),"edit routing");
 require(Bank::refinementAge(0.)==0.&&Bank::refinementAge(10.)==.25&&Bank::refinementAge(25.)==.25&&Bank::refinementAge(100.)==.45,"grain policy endpoints");
 require(Bank::refinementAge(NAN)==0.,"grain policy sanitization");
 require(skelly::MetaTest::adaptiveGrainFactor(1.,220.,0.)==1.,"grain neutral exact");
 require(skelly::MetaTest::adaptiveGrainFactor(1.,82.,.45)>skelly::MetaTest::adaptiveGrainFactor(1.,220.,.45),"bass protection");
 require(skelly::MetaTest::adaptiveGrainFactor(1.2,220.,.45)==1.,"large shift retains geometry");
 require(skelly::MetaTest::adaptiveGrainFactor(NAN,220.,.45)==1.,"grain invalid safe");
 for(int fs:{44100,48000,96000,192000}){
  skelly::AlignedLevel level;level.prepare(fs);
  for(int i=0;i<fs/4;++i){const float v=float(.2*std::sin(i*.31));float d[2]{v,-.7f*v},w[2]{.8f*v,-.56f*v};const float a=w[0],b=w[1];level.process(d,w,2,1.,0.);require(w[0]==a&&w[1]==b,"level neutral changed audio");}
  level.reset();double in=0.,out=0.;for(int i=0;i<fs/2;++i){const float v=float(.2*std::sin(i*.31));float d[2]{v,-.7f*v},w[2]{.8f*v,-.56f*v};const float a=w[0];level.process(d,w,2,1.,.8);require(std::isfinite(w[0])&&std::abs(w[1]+.7f*w[0])<1.e-6f&&std::abs(w[0])<=1.,"level stereo/headroom");if(i>fs/4){in+=double(a)*a;out+=double(w[0])*w[0];}}
  require(out>in&&out<in*1.6,"level recovery bounds");
  float d[2]{.5f,-.35f},w[2]{.4f,-.28f};level.process(d,w,2,0.,.8);require(w[0]==.4f&&w[1]==-.28f,"level dry anchor changed");
  skelly::TransferAir air;air.prepare(fs,2);
  for(int i=0;i<fs/10;++i){float d[2]{.3f,-.21f},w[2]{.1f,-.07f};air.process(d,w,2,fs/220.,true,0.,.8);require(w[0]==.1f&&w[1]==-.07f,"air dry anchor");}
  air.reset();for(int i=0;i<fs/10;++i){float v=float(.15*std::sin(i*.7));float d[2]{v,-.7f*v},w[2]{.5f*v,-.35f*v};air.process(d,w,2,fs/220.,true,1.,.8);require(std::isfinite(w[0])&&std::abs(w[1]+.7f*w[0])<1.e-6f&&std::abs(w[0])<1.,"air stereo/headroom");}
 }
 std::cout<<"PASS: retired mapping and transferred air guard\n";
}
}
