#pragma once
#include "HarmonicAirGuard.hpp"
#include <algorithm>
#include <array>
#include <cmath>
namespace skelly {
// Borrow TESTTUNE's periodicity classifier, but restore ONLY corrected
// wet-band energy: never add the original-pitch waveform. Shared stereo gain.
class TransferAir {
public:
    void prepare(double fs,int channels){pole_=std::exp(-6.283185307179586*std::min(3400.,fs*.38)/fs);a_=1.-std::exp(-1./(.010*fs));guard_.prepare(fs,channels);reset();}
    void reset() noexcept {guard_.reset();dlo_.fill(0.);wlo_.fill(0.);dp_=wp_=0.;gain_=1.;}
    void process(const float d[2],float w[2],int ch,double period,bool voiced,double eligibility,double strength) noexcept {
        float dh[2]{},wh[2]{};double dp=0.,wp=0.;
        for(int c=0;c<ch;++c){dlo_[c]=pole_*dlo_[c]+(1.-pole_)*d[c];wlo_[c]=pole_*wlo_[c]+(1.-pole_)*w[c];dh[c]=float(d[c]-dlo_[c]);wh[c]=float(w[c]-wlo_[c]);dp+=double(dh[c])*dh[c];wp+=double(wh[c])*wh[c];}
        dp_+=a_*(dp-dp_);wp_+=a_*(wp-wp_);if(dp_<1.e-20)dp_=0.;if(wp_<1.e-20)wp_=0.;
        const double harmonic=guard_.push(dh,ch,period,voiced);
        double target=1.;if(voiced&&dp_>1.e-7&&wp_>dp_*.1&&wp_<dp_*10.)target=1.+strength*(1.-.85*harmonic)*(std::clamp(std::sqrt(dp_/wp_),.78,1.28)-1.);
        gain_+=a_*(target-gain_);if(!voiced||eligibility<=0.)return;
        double peak=0.,old=0.,out[2]{};for(int c=0;c<ch;++c){old=std::max(old,std::abs(double(w[c])));out[c]=w[c]+eligibility*(gain_-1.)*wh[c];peak=std::max(peak,std::abs(out[c]));}
        const double scale=peak>std::max(1.,old)?std::max(1.,old)/peak:1.;for(int c=0;c<ch;++c)w[c]=float(out[c]*scale);
    }
private:
    HarmonicAirGuard guard_;std::array<double,2>dlo_{},wlo_{};double pole_=0.,a_=0.,dp_=0.,wp_=0.,gain_=1.;
};
}
