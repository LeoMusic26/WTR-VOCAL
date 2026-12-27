// Motor DSP propio de WTR VOCAL (sin dependencia de JUCE). No replica los algoritmos originales.
#pragma once
#include <cmath>
#include <algorithm>
namespace wtr {
constexpr float kPi = 3.14159265358979f;
inline float db(float g){ return 20.f*std::log10(std::max(g,1e-9f)); }
inline float lin(float d){ return std::pow(10.f,d/20.f); }

struct Biquad {
    enum Type { HP, LP, Bell, LowShelf, HighShelf, BandPass };
    float b0=1,b1=0,b2=0,a1=0,a2=0; float z1[2]={},z2[2]={};
    void set(Type t,double sr,float f,float q,float g=0){
        f=std::min(f,float(sr*0.49));
        float w=2*kPi*f/float(sr),c=std::cos(w),al=std::sin(w)/(2*q),A=std::pow(10.f,g/40),s=2*std::sqrt(A)*al,a0;
        switch(t){
        case HP: b0=(1+c)/2;b1=-(1+c);b2=b0;a0=1+al;a1=-2*c;a2=1-al;break;
        case LP: b0=(1-c)/2;b1=1-c;b2=b0;a0=1+al;a1=-2*c;a2=1-al;break;
        case BandPass: b0=al;b1=0;b2=-al;a0=1+al;a1=-2*c;a2=1-al;break;
        case Bell: b0=1+al*A;b1=-2*c;b2=1-al*A;a0=1+al/A;a1=-2*c;a2=1-al/A;break;
        case LowShelf: b0=A*((A+1)-(A-1)*c+s);b1=2*A*((A-1)-(A+1)*c);b2=A*((A+1)-(A-1)*c-s);
            a0=(A+1)+(A-1)*c+s;a1=-2*((A-1)+(A+1)*c);a2=(A+1)+(A-1)*c-s;break;
        default: b0=A*((A+1)+(A-1)*c+s);b1=-2*A*((A-1)+(A+1)*c);b2=A*((A+1)+(A-1)*c-s);
            a0=(A+1)-(A-1)*c+s;a1=2*((A-1)-(A+1)*c);a2=(A+1)-(A-1)*c-s;
        }
        b0/=a0;b1/=a0;b2/=a0;a1/=a0;a2/=a0;
    }
    float run(float x,int ch){ float y=b0*x+z1[ch]; z1[ch]=b1*x-a1*y+z2[ch]; z2[ch]=b2*x-a2*y; return y; }
};
struct OnePole {
    float a=0,z[2]={};
    void set(double sr,float f){ a=std::exp(-2*kPi*std::min(f,float(sr*0.49))/float(sr)); }
    float lp(float x,int ch){ return z[ch]=x+a*(z[ch]-x); }
};
struct Env {
    float at=0,rt=0,v=0;
    void set(double sr,float aMs,float rMs){ at=std::exp(-1000.f/(aMs*float(sr))); rt=std::exp(-1000.f/(rMs*float(sr))); }
    float run(float x){ float c=x>v?at:rt; return v=x+c*(v-x); }
};
struct Comp {
    Env e; float thr=0,ratio=1,mix=1,makeup=0,grDb=0;
    void run(float* s,int n){
        float pk=0; for(int c=0;c<n;++c) pk=std::max(pk,std::abs(s[c]));
        float over=db(e.run(pk))-thr; grDb=over>0?over*(1/ratio-1):0;
        float g=(1-mix+mix*lin(grDb))*lin(makeup); for(int c=0;c<n;++c) s[c]*=g;
    }
};
// Banda con EQ dinámico. Threshold "auto": compara la banda con su propio promedio lento.
struct DynBand {
    Biquad eq,det; Env fast,slow; double sr=48000; float f=1000,q=1,g=0,range=0; int type=Biquad::Bell,count=0;
    void set(double s,int t,float freq,float qq,float gain,float r){
        sr=s;type=t;f=freq;q=qq;g=gain;range=r; det.set(Biquad::BandPass,s,f,q);
        fast.set(s,5,80); slow.set(s,400,1500); eq.set(Biquad::Type(t),s,f,q,g);
    }
    void run(float* s,int n){
        if(range!=0){
            float pk=0; for(int c=0;c<n;++c) pk=std::max(pk,std::abs(det.run(s[c],c)));
            float over=db(fast.run(pk))-db(slow.run(pk));
            if(++count>=16){ count=0; eq.set(Biquad::Type(type),sr,f,q,g+range*std::clamp(over/6.f,0.f,1.f)); }
        }
        for(int c=0;c<n;++c) s[c]=eq.run(s[c],c);
    }
};
struct DeEsser { // modo Split, detector pasa-altos
    Biquad det; OnePole split; Env e; float thr=0,grDb=0;
    void set(double sr,float f,float t){ det.set(Biquad::HP,sr,f,0.707f); split.set(sr,f); e.set(sr,0.5f,60); thr=t; }
    void run(float* s,int n){
        float pk=0; for(int c=0;c<n;++c) pk=std::max(pk,std::abs(det.run(s[c],c)));
        grDb=std::min(0.f,thr-db(e.run(pk))); float g=lin(grDb);
        for(int c=0;c<n;++c){ float lo=split.lp(s[c],c); s[c]=lo+(s[c]-lo)*g; }
    }
};
struct Params {
    bool on[7]={true,true,true,true,true,true,true};
    // EQ1: f, Q, ganancia, rango (bandas 2-5); corte bajo y alto aparte
    float lc=103.2f,lcQ=0.795f,hc1=19714;
    float b1[4][4]={{433.5f,1.59f,-0.43f,-4.51f},{3641,2.25f,-0.87f,-2.50f},{290.7f,1,-1.03f,-4.44f},{614.7f,1.72f,-1.06f,-3.10f}};
    float hc2=14948; float b2[2][4]={{3819,4.89f,0,-4.48f},{148.9f,3.54f,0,-2.64f}};
    // 6050 (estimado de las perillas)
    float sThr=-30,sRatio=2,sGain=10,oPeak=50,oGain=5.5f;
    // SSL (estimado)
    float hp=95,lp=12400,lfF=200,lfG=-1,lmF=270,lmG=-2,lmQ=2,hmF=3400,hmG=-1.5f,hmQ=2.8f,hfF=8700,hfG=2,cThr=-4,cRatio=5,cRel=100,cMix=44;
    float gate=-69.9f,comp=-6.4f,rvGain=-3.7f;
    float de1F=3939,de1T=-21.4f,de2F=5752,de2T=-19.6f;
};
class Chain {
    double sr=48000; Params p;
    Biquad lc[4],hc2,sHp,sLp,sEq[4]; OnePole sHp1,hc1; DynBand e1[4],e2[2];
    Comp sst,opto,sslC,rvox; DeEsser de[2]; Env gateEnv;
public:
    float stripGr() const { return p.on[1]?sst.grDb+opto.grDb:0; }
    float deGr(int i) const { return p.on[4+i]?de[i].grDb:0; }
    void prepare(double s){ *this=Chain(); sr=s; update(p); }
    void update(const Params& np){
        p=np;
        const float bw[4]={0.5098f,0.6013f,0.9000f,2.5629f}; // Butterworth 8.º orden = 48 dB/oct
        for(int i=0;i<4;++i) lc[i].set(Biquad::HP,sr,p.lc,i==3?bw[i]*p.lcQ:bw[i]);
        hc1.set(sr,p.hc1); hc2.set(Biquad::LP,sr,p.hc2,0.707f);
        for(int i=0;i<4;++i) e1[i].set(sr,i==2?Biquad::LowShelf:Biquad::Bell,p.b1[i][0],i==2?0.707f:p.b1[i][1],p.b1[i][2],p.b1[i][3]);
        for(int i=0;i<2;++i) e2[i].set(sr,Biquad::Bell,p.b2[i][0],p.b2[i][1],p.b2[i][2],p.b2[i][3]);
        sst.thr=p.sThr; sst.ratio=p.sRatio; sst.makeup=p.sGain; sst.e.set(sr,10,100);
        opto.thr=-p.oPeak*0.5f; opto.ratio=3; opto.makeup=p.oGain; opto.e.set(sr,10,300);
        sHp.set(Biquad::HP,sr,p.hp,1.f); sHp1.set(sr,p.hp); sLp.set(Biquad::LP,sr,p.lp,0.707f);
        sEq[0].set(Biquad::LowShelf,sr,p.lfF,0.707f,p.lfG); sEq[1].set(Biquad::Bell,sr,p.lmF,p.lmQ,p.lmG);
        sEq[2].set(Biquad::Bell,sr,p.hmF,p.hmQ,p.hmG); sEq[3].set(Biquad::HighShelf,sr,p.hfF,0.707f,p.hfG);
        sslC.thr=p.cThr-18; sslC.ratio=p.cRatio; sslC.mix=p.cMix/100; sslC.e.set(sr,3,p.cRel);
        rvox.thr=p.comp; rvox.ratio=3; rvox.makeup=p.rvGain; rvox.e.set(sr,5,120);
        gateEnv.set(sr,1,150);
        de[0].set(sr,p.de1F,p.de1T); de[1].set(sr,p.de2F,p.de2T);
    }
    void process(float* s,int n){ // una muestra por canal; orden fijo de la cadena
        if(p.on[0]){ for(int c=0;c<n;++c){ for(auto& f:lc) s[c]=f.run(s[c],c); s[c]=hc1.lp(s[c],c);} for(auto& b:e1) b.run(s,n); }
        if(p.on[1]){ sst.run(s,n); opto.run(s,n); } // British E pendiente: sin unidades
        if(p.on[2]){
            for(int c=0;c<n;++c){ float x=sHp.run(s[c],c); x-=sHp1.lp(x,c); x=sLp.run(x,c); for(auto& f:sEq) x=f.run(x,c); s[c]=x; }
            sslC.run(s,n);
        }
        if(p.on[3]){
            float pk=0; for(int c=0;c<n;++c) pk=std::max(pk,std::abs(s[c]));
            float under=db(gateEnv.run(pk))-p.gate; if(under<0){ float g=lin(std::max(under,-40.f)); for(int c=0;c<n;++c) s[c]*=g; }
            rvox.run(s,n);
        }
        if(p.on[4]) de[0].run(s,n);
        if(p.on[5]) de[1].run(s,n);
        if(p.on[6]){ for(int c=0;c<n;++c) s[c]=hc2.run(s[c],c); for(auto& b:e2) b.run(s,n); }
    }
};
}
