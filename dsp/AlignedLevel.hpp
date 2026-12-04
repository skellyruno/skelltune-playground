#pragma once
#include <algorithm>
#include <cmath>
namespace skelly {
// Two-timescale aligned dry/wet energy balance. Stereo linked. The long
// meter discourages tracking individual glottal pulses, the fast meter
// corrects syllable dips. Never boosts silence or injects dry pitch.
class AlignedLevel {
public:
 void prepare(double fs) noexcept {fs=std::clamp(fs,8000.,192000.);fast_=1.-std::exp(-1./(.014*fs));slow_=1.-std::exp(-1./(.038*fs));slew_=1.-std::exp(-1./(.009*fs));gate_=1.-std::exp(-1./(.004*fs));reset();}
 void reset() noexcept {df_=wf_=ds_=ws_=activity_=0.;gain_=goal_=1.;clock_=0;}
 void process(const float* d,float* w,int ch,double eligible,double strength) noexcept {
  double a=0.,b=0.,peak=0.;for(int c=0;c<ch;++c){a+=double(d[c])*d[c];b+=double(w[c])*w[c];peak=std::max(peak,std::abs(double(w[c])));}
  a/=ch;b/=ch;df_+=fast_*(a-df_);wf_+=fast_*(b-wf_);ds_+=slow_*(a-ds_);ws_+=slow_*(b-ws_);if(df_<1.e-20)df_=0.;if(wf_<1.e-20)wf_=0.;if(ds_<1.e-20)ds_=0.;if(ws_<1.e-20)ws_=0.;
  activity_+=gate_*(eligible-activity_);
  if((clock_++&15u)==0){goal_=1.;if(eligible>0.&&df_>2.e-6&&ds_>2.e-6&&wf_>df_*.24&&ws_>ds_*.24){const double ratio=std::sqrt((.65*df_+.35*ds_)/(.65*wf_+.35*ws_));goal_=1.+strength*(std::clamp(ratio,.83,1.26)-1.);}}
  gain_+=slew_*(goal_-gain_);if(eligible<=0.||peak>=1.||strength<=0.)return;const double g=1.+eligible*activity_*(gain_-1.);const double cap=peak*g>1.?1./peak:g;for(int c=0;c<ch;++c)w[c]=float(w[c]*cap);
 }
private:double fast_=0.,slow_=0.,slew_=0.,gate_=0.,df_=0.,wf_=0.,ds_=0.,ws_=0.,activity_=0.,gain_=1.,goal_=1.;unsigned clock_=0;
};
}
