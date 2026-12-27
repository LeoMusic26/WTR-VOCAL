#include "../Source/DSP/Chain.h"
#include <cstdio>
#include <cstdlib>
int main(){
    for(double sr:{44100.0,48000.0,88200.0,96000.0,192000.0}){
        wtr::Chain c; c.prepare(sr); float peak=0;
        for(int i=0;i<int(sr*3);++i){
            float x=0.25f*std::sin(2*wtr::kPi*220*i/float(sr))+0.05f*(std::rand()/float(RAND_MAX)*2-1);
            float s[2]={x,x}; c.process(s,2);
            if(!std::isfinite(s[0])){ puts("FALLO"); return 1; }
            if(i>sr) peak=std::max(peak,std::abs(s[0]));
        }
        printf("%.0f Hz  pico %.1f dBFS\n",sr,wtr::db(peak));
    }
}
