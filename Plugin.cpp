#include <juce_audio_processors/juce_audio_processors.h>
#include "DSP/Chain.h"

// Tabla única de parámetros: ID estable, rango y destino en el motor.
template<class Fn> static void forEachParam(wtr::Params& p, Fn f){
    #define P(id,ref,lo,hi) f(juce::String(id), ref, float(lo), float(hi))
    P("eq1_lowcut",p.lc,20,1000); P("eq1_lowcut_q",p.lcQ,0.1,4); P("eq1_highcut",p.hc1,1000,22000);
    auto band=[&](const juce::String& id, float* b){
        P(id+"_freq",b[0],20,22000); P(id+"_q",b[1],0.1,20); P(id+"_gain",b[2],-18,18); P(id+"_range",b[3],-18,18); };
    for(int i=0;i<4;++i) band("eq1_band"+juce::String(i+2), p.b1[i]);
    P("s6050_thresh",p.sThr,-48,0); P("s6050_ratio",p.sRatio,2,20); P("s6050_gain",p.sGain,-24,24);
    P("s6050_opto_peak",p.oPeak,0,100); P("s6050_opto_gain",p.oGain,-24,24);
    P("ssl_hpf",p.hp,16,350); P("ssl_lpf",p.lp,3000,22000);
    P("ssl_lf_freq",p.lfF,30,450); P("ssl_lf_gain",p.lfG,-15,15);
    P("ssl_lmf_freq",p.lmF,200,2500); P("ssl_lmf_gain",p.lmG,-15,15); P("ssl_lmf_q",p.lmQ,0.5,3);
    P("ssl_hmf_freq",p.hmF,600,7000); P("ssl_hmf_gain",p.hmG,-15,15); P("ssl_hmf_q",p.hmQ,0.5,3);
    P("ssl_hf_freq",p.hfF,1500,16000); P("ssl_hf_gain",p.hfG,-15,15);
    P("ssl_comp_thresh",p.cThr,-20,10); P("ssl_comp_ratio",p.cRatio,1,20); P("ssl_comp_release",p.cRel,100,4000); P("ssl_comp_mix",p.cMix,0,100);
    P("rvox_gate",p.gate,-80,0); P("rvox_comp",p.comp,-36,0); P("rvox_gain",p.rvGain,-36,0);
    P("deess1_freq",p.de1F,2000,16000); P("deess1_thresh",p.de1T,-80,0);
    P("deess2_freq",p.de2F,2000,16000); P("deess2_thresh",p.de2T,-80,0);
    P("eq2_highcut",p.hc2,1000,22000);
    for(int i=0;i<2;++i) band("eq2_band"+juce::String(i+2), p.b2[i]);
    #undef P
}
static const char* kModules[7]={"eq1","s6050","ssl","rvox","deess1","deess2","eq2"};

static juce::AudioProcessorValueTreeState::ParameterLayout layout(){
    juce::AudioProcessorValueTreeState::ParameterLayout l; wtr::Params d;
    for(auto* m:kModules) l.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{juce::String(m)+"_on",1},juce::String(m)+" on",true));
    forEachParam(d,[&](const juce::String& id,float& v,float lo,float hi){
        l.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{id,1},id,juce::NormalisableRange<float>(lo,hi),v)); });
    for(auto* id:{"in_gain","out_gain"}) l.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{id,1},id,juce::NormalisableRange<float>(-24,24),0.0f));
    return l;
}

struct UiData {
    std::atomic<float> inPk{0},outPk{0},grStrip{0},grDe1{0},grDe2{0};
    juce::ValueTree ab[2],clip; int cur=0;
};
#include "Editor.h"

struct WtrVocal : juce::AudioProcessor {
    UiData ui; float inG=1,outG=1;
    juce::AudioProcessorValueTreeState state{*this,nullptr,"WTRVOCAL",layout()};
    wtr::Chain chain; wtr::Params params;
    std::vector<std::atomic<float>*> raw; std::vector<float> last;

    WtrVocal() : AudioProcessor(BusesProperties().withInput("In",juce::AudioChannelSet::stereo()).withOutput("Out",juce::AudioChannelSet::stereo())) {
        for(auto* m:kModules) raw.push_back(state.getRawParameterValue(juce::String(m)+"_on"));
        forEachParam(params,[&](const juce::String& id,float&,float,float){ raw.push_back(state.getRawParameterValue(id)); });
        last.assign(raw.size(),-1.0e9f);
    }
    // Sin asignaciones de memoria: seguro en el hilo de audio.
    void pull(){
        bool changed=false;
        for(size_t i=0;i<raw.size();++i){ float v=raw[i]->load(); if(v!=last[i]){ last[i]=v; changed=true; } }
        if(!changed) return;
        for(int i=0;i<7;++i) params.on[i]=last[size_t(i)]>0.5f;
        size_t k=7;
        float* dst[]={&params.lc,&params.lcQ,&params.hc1};
        for(auto* d:dst) *d=last[k++];
        for(auto& b:params.b1) for(auto& v:b) v=last[k++];
        float* mid[]={&params.sThr,&params.sRatio,&params.sGain,&params.oPeak,&params.oGain,&params.hp,&params.lp,&params.lfF,&params.lfG,
            &params.lmF,&params.lmG,&params.lmQ,&params.hmF,&params.hmG,&params.hmQ,&params.hfF,&params.hfG,
            &params.cThr,&params.cRatio,&params.cRel,&params.cMix,&params.gate,&params.comp,&params.rvGain,
            &params.de1F,&params.de1T,&params.de2F,&params.de2T,&params.hc2};
        for(auto* d:mid) *d=last[k++];
        for(auto& b:params.b2) for(auto& v:b) v=last[k++];
        chain.update(params);
    }
    void prepareToPlay(double sr,int) override { chain.prepare(sr); std::fill(last.begin(),last.end(),-1.0e9f); pull(); }
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout& b) const override {
        auto out=b.getMainOutputChannelSet();
        return out==b.getMainInputChannelSet() && (out==juce::AudioChannelSet::mono()||out==juce::AudioChannelSet::stereo());
    }
    void processBlock(juce::AudioBuffer<float>& buf,juce::MidiBuffer&) override {
        juce::ScopedNoDenormals nd; pull();
        const int n=juce::jmin(2,buf.getNumChannels()); float s[2]={};
        const float ig=juce::Decibels::decibelsToGain(state.getRawParameterValue("in_gain")->load());
        const float og=juce::Decibels::decibelsToGain(state.getRawParameterValue("out_gain")->load());
        buf.applyGainRamp(0,buf.getNumSamples(),inG,ig); inG=ig;
        ui.inPk=juce::jmax(ui.inPk.load(),buf.getMagnitude(0,buf.getNumSamples()));
        for(int i=0;i<buf.getNumSamples();++i){
            for(int c=0;c<n;++c) s[c]=buf.getSample(c,i);
            chain.process(s,n);
            for(int c=0;c<n;++c) buf.setSample(c,i,s[c]);
        }
        buf.applyGainRamp(0,buf.getNumSamples(),outG,og); outG=og;
        ui.outPk=juce::jmax(ui.outPk.load(),buf.getMagnitude(0,buf.getNumSamples()));
        ui.grStrip=chain.stripGr(); ui.grDe1=chain.deGr(0); ui.grDe2=chain.deGr(1);
    }
    juce::AudioProcessorEditor* createEditor() override { return new WtrEditor(*this,state,ui); }
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "WTR VOCAL"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return "LEOMUSIC - VOCAL CHAIN"; }
    void changeProgramName(int,const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock& m) override { if(auto x=state.copyState().createXml()) copyXmlToBinary(*x,m); }
    void setStateInformation(const void* d,int n) override {
        if(auto x=getXmlFromBinary(d,n)) if(x->hasTagName(state.state.getType())) state.replaceState(juce::ValueTree::fromXml(*x));
    }
};
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){ return new WtrVocal(); }
