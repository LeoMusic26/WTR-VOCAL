// Interfaz de rack de WTR VOCAL (lienzo 1536x1024 escalable). Se incluye desde Plugin.cpp.
#pragma once
using APVTS = juce::AudioProcessorValueTreeState;
static juce::Font fnt(float h,bool b=true){ return juce::Font(juce::FontOptions(h,b?juce::Font::bold:juce::Font::plain)); }

struct RackLook : juce::LookAndFeel_V4 {
    RackLook(){
        setColour(juce::Slider::textBoxTextColourId,juce::Colour(0xfff1efe8));
        setColour(juce::Slider::textBoxBackgroundColourId,juce::Colour(0xff0b0b0c));
        setColour(juce::Slider::textBoxOutlineColourId,juce::Colour(0xff3c3d40));
        setColour(juce::TextButton::buttonColourId,juce::Colour(0xff151618));
        setColour(juce::TextButton::buttonOnColourId,juce::Colour(0xffb87a18));
    }
    void drawRotarySlider(juce::Graphics& g,int x,int y,int w,int h,float pos,float a0,float a1,juce::Slider&) override {
        float R=juce::jmin(w,h)*0.5f, r=R*0.72f, cx=x+w*0.5f, cy=y+h*0.5f, a=a0+pos*(a1-a0);
        g.setColour(juce::Colour(0xffd9d7d0));
        for(int i=0;i<=10;++i){ float t=a0+i*(a1-a0)/10, s=std::sin(t), c=-std::cos(t);
            g.drawLine(cx+s*R*0.86f,cy+c*R*0.86f,cx+s*R*0.98f,cy+c*R*0.98f,1.6f); }
        for(int i=5;i>0;--i){ g.setColour(juce::Colours::black.withAlpha(0.12f)); g.fillEllipse(cx-r-i+3,cy-r-i+7,2*(r+i),2*(r+i)); }
        g.setGradientFill({juce::Colour(0xffe8eaee),cx-r,cy-r,juce::Colour(0xff2a2b2e),cx+r*0.7f,cy+r,false}); g.fillEllipse(cx-r,cy-r,2*r,2*r);
        float k=r*0.9f;
        g.setColour(juce::Colour(0xff0d0d0e)); g.fillEllipse(cx-k,cy-k,2*k,2*k);
        for(int i=0;i<36;++i){ float t=i*juce::MathConstants<float>::twoPi/36;
            g.setColour(juce::Colours::white.withAlpha(0.10f)); g.drawLine(cx+std::sin(t)*k*0.82f,cy-std::cos(t)*k*0.82f,cx+std::sin(t)*k,cy-std::cos(t)*k,1.5f); }
        float c=r*0.72f;
        g.setGradientFill({juce::Colour(0xff55575b),cx-c*0.5f,cy-c,juce::Colour(0xff121315),cx+c*0.3f,cy+c,false}); g.fillEllipse(cx-c,cy-c,2*c,2*c);
        juce::Path p; p.addRoundedRectangle(-2.0f,-k,4.0f,k*0.55f,2.0f);
        g.setColour(juce::Colour(0xfff4f2ea)); g.fillPath(p,juce::AffineTransform::rotation(a).translated(cx,cy));
    }
    void drawLinearSlider(juce::Graphics& g,int x,int y,int w,int h,float pos,float,float,juce::Slider::SliderStyle,juce::Slider&) override {
        float cx=x+w*0.5f;
        g.setColour(juce::Colour(0xff050505)); g.fillRoundedRectangle(cx-5,float(y),10,float(h),5);
        g.setColour(juce::Colour(0xff8d8f93)); for(int i=0;i<=10;++i) g.fillRect(cx-22,y+i*h/10.0f,10.0f,1.0f);
        g.setGradientFill({juce::Colour(0xfff0f0f0),cx,pos-18,juce::Colour(0xff55575a),cx,pos+18,false}); g.fillRoundedRectangle(cx-17,pos-18,34,36,3);
        g.setColour(juce::Colour(0xff202124)); g.fillRect(cx-17,pos-1.5f,34.0f,3.0f);
    }
    void drawToggleButton(juce::Graphics& g,juce::ToggleButton& b,bool,bool) override {
        auto r=b.getLocalBounds().toFloat().withTrimmedBottom(26).reduced(4); bool on=b.getToggleState();
        auto col=juce::Colour::fromString(b.getProperties()["col"].toString());
        if(on){ g.setColour(col.withAlpha(0.25f)); g.fillRoundedRectangle(r.expanded(4),8); }
        g.setColour(juce::Colour(0xff0a0a0a)); g.fillRoundedRectangle(r,5);
        g.setGradientFill({on?col.brighter(0.7f):juce::Colour(0xff3a3b3e),r.getX(),r.getY(),on?col:juce::Colour(0xff1c1d1f),r.getX(),r.getBottom(),false});
        g.fillRoundedRectangle(r.reduced(4),3);
        g.setColour(on?col.brighter(0.5f):juce::Colour(0xff77797d)); g.setFont(fnt(19));
        g.drawText(b.getButtonText(),0,b.getHeight()-25,b.getWidth(),22,juce::Justification::centred);
    }
};

struct Knob : juce::Component {
    juce::Slider s; juce::String label; bool dark=false; std::unique_ptr<APVTS::SliderAttachment> a;
    void init(APVTS& st,const juce::String& id,const juce::String& text,const juce::String& unit,bool fader=false){
        label=text; a.reset();
        s.setSliderStyle(fader?juce::Slider::LinearVertical:juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle(juce::Slider::TextBoxBelow,false,92,22);
        a=std::make_unique<APVTS::SliderAttachment>(st,id,s);
        s.textFromValueFunction=[unit](double v){ return juce::String(v,std::abs(v)>=100?0:1)+" "+unit; };
        s.updateText(); addAndMakeVisible(s);
    }
    void paint(juce::Graphics& g) override { g.setColour(dark?juce::Colour(0xff17150f):juce::Colour(0xffeceae3)); g.setFont(fnt(16));
        g.drawText(label,0,0,getWidth(),20,juce::Justification::centred); }
    void resized() override { s.setBounds(getLocalBounds().withTrimmedTop(20)); }
};

struct Rack : juce::Component {
    static constexpr int W=1536,H=1024;
    APVTS& st; UiData& ui; juce::Image bg;
    float in=0,out=0,gr=0,gr1=0,gr2=0;
    juce::OwnedArray<Knob> knobs; juce::OwnedArray<juce::ToggleButton> powers; juce::OwnedArray<juce::TextButton> buttons;
    std::vector<std::unique_ptr<APVTS::ButtonAttachment>> batt;
    Knob* eqKnob[2][4]; juce::TextButton* bandBtn[2][4]={};
    struct Panel : juce::Component { juce::String title; juce::OwnedArray<Knob> k; juce::TextButton close{"CERRAR"};
        void paint(juce::Graphics& g) override { g.fillAll(juce::Colour(0xf51b1c1f)); g.setColour(juce::Colour(0xffb0b2b6)); g.drawRect(getLocalBounds(),3);
            g.setColour(juce::Colours::white); g.setFont(fnt(24)); g.drawText(title,0,10,getWidth(),34,juce::Justification::centred); } } panel;

    static int mx(int i){ return 190+i*165; } // x del módulo i
    Knob* knob(const juce::String& id,const juce::String& text,const juce::String& unit,int x,int y,int w,int h,bool fader=false,bool dark=false){
        auto* k=knobs.add(new Knob()); k->dark=dark; k->init(st,id,text,unit,fader); k->setBounds(x,y,w,h); addAndMakeVisible(k); return k; }
    juce::TextButton* button(const juce::String& t,int x,int y,int w,int h,std::function<void()> fn){
        auto* b=buttons.add(new juce::TextButton(t)); b->setBounds(x,y,w,h); b->onClick=std::move(fn); addAndMakeVisible(b); return b; }

    void selectBand(int eq,int band){
        auto p=juce::String(eq==0?"eq1":"eq2")+"_band"+juce::String(band)+"_";
        const char* ids[4]={"freq","gain","range","q"}; const char* names[4]={"FREQ","GAIN","DYN RANGE","Q"}; const char* un[4]={"Hz","dB","dB",""};
        for(int i=0;i<4;++i){ eqKnob[eq][i]->init(st,p+ids[i],names[i],un[i]); eqKnob[eq][i]->resized(); }
        for(int i=0;i<4;++i) if(bandBtn[eq][i]) bandBtn[eq][i]->setToggleState(i+2==band,juce::dontSendNotification);
    }
    void showAll(const juce::String& mod,const juce::String& title){
        panel.k.clear(); panel.title=title+" - TODOS LOS CONTROLES";
        wtr::Params d; int n=0;
        forEachParam(d,[&](const juce::String& id,float&,float,float){
            if(!id.startsWith(mod+"_")) return;
            auto* k=panel.k.add(new Knob()); k->init(st,id,id.fromFirstOccurrenceOf("_",false,false).replace("_"," ").toUpperCase(),"");
            k->setBounds(30+(n%7)*150,55+(n/7)*170,140,160); panel.addAndMakeVisible(k); ++n; });
        panel.setBounds(228,150,1080,70+((n+6)/7)*170+40); panel.close.setBounds(480,panel.getHeight()-45,120,32);
        panel.setVisible(true); panel.toFront(true);
    }
    void reset(){ for(auto* p:st.processor.getParameters()) p->setValueNotifyingHost(p->getDefaultValue()); }
    void swapAB(int to){ if(to==ui.cur) return; ui.ab[ui.cur]=st.copyState(); ui.cur=to; if(ui.ab[to].isValid()) st.replaceState(ui.ab[to].createCopy()); }

    Rack(APVTS& s,UiData& u):st(s),ui(u){
        const char* titles[7]={"EQ 1","STRIP","CONSOLE","LEVEL","DE-ESS 1","DE-ESS 2","EQ 2"};
        const char* tags[7]={"EQ","COMP","EQ+DYN","GATE","DE-ESS","DE-ESS","EQ"};
        knob("in_gain","","dB",44,235,124,140,false,false);
        knob("out_gain","","dB",1368,235,124,140,false,true);
        for(int e=0;e<2;++e){
            int x=mx(e==0?0:6), n=e==0?4:2;
            for(int i=0;i<n;++i) bandBtn[e][i]=button("B"+juce::String(i+2),x+12+i*(140/n),235,140/n-4,28,[this,e,i]{ selectBand(e,i+2); });
            const int y[4]={270,405,540,670}, h[4]={132,132,128,112};
            for(int i=0;i<4;++i){ eqKnob[e][i]=knobs.add(new Knob()); eqKnob[e][i]->setBounds(x+15,y[i],132,h[i]); addAndMakeVisible(eqKnob[e][i]); }
            selectBand(e,2);
        }
        int x=mx(1); knob("s6050_thresh","THRESHOLD","dB",x+22,345,118,122,false,true); knob("s6050_ratio","RATIO",":1",x+22,470,118,122,false,true);
        knob("s6050_gain","GAIN","dB",x+4,598,78,110,false,true); knob("s6050_opto_gain","OPTO G","dB",x+80,598,78,110,false,true);
        knob("s6050_opto_peak","PEAK RED","",x+38,714,86,108,false,true);
        x=mx(2); knob("ssl_comp_thresh","THRESHOLD","dB",x+18,235,126,142); knob("ssl_comp_ratio","RATIO",":1",x+18,385,126,142);
        const char* g4[4]={"hf","hmf","lmf","lf"}; const char* n4[4]={"HF","HMF","LMF","LF"};
        for(int i=0;i<4;++i) knob(juce::String("ssl_")+g4[i]+"_gain",n4[i],"dB",x+4+(i%2)*78,545+(i/2)*135,78,120);
        x=mx(3); knob("rvox_comp","COMP","dB",x+4,240,70,570,true); knob("rvox_gate","GATE","dB",x+70,270,92,135); knob("rvox_gain","GAIN","dB",x+70,450,92,135);
        for(int i=0;i<2;++i){ auto p="deess"+juce::String(i+1)+"_"; x=mx(4+i);
            knob(p+"freq","FREQ","Hz",x+12,240,138,165); knob(p+"thresh","THRESHOLD","dB",x+12,440,138,165); }
        for(int i=0;i<7;++i){
            auto* b=powers.add(new juce::ToggleButton(tags[i])); b->setBounds(mx(i)+38,838,86,66);
            b->getProperties().set("col",juce::Colour(i==3?0xffd93a28:0xffe8a020).toString()); addAndMakeVisible(b);
            batt.push_back(std::make_unique<APVTS::ButtonAttachment>(st,juce::String(kModules[i])+"_on",*b));
            juce::String id=kModules[i], t=titles[i];
            button("+",mx(i)+130,868,26,26,[this,id,t]{ showAll(id,t); });
        }
        button("A",1062,42,44,40,[this]{ swapAB(0); }); button("B",1112,42,44,40,[this]{ swapAB(1); });
        button("COPY",1164,42,72,40,[this]{ ui.clip=st.copyState(); });
        button("PASTE",1242,42,74,40,[this]{ if(ui.clip.isValid()) st.replaceState(ui.clip.createCopy()); });
        button("RESET",1322,42,76,40,[this]{ reset(); });
        button("LEOMUSIC - VOCAL CHAIN (restaurar)",660,42,340,40,[this]{ reset(); });
        addChildComponent(panel); panel.addAndMakeVisible(panel.close); panel.close.onClick=[this]{ panel.setVisible(false); };
        makeBackground();
    }

    static void screw(juce::Graphics& g,float x,float y,float r){
        g.setColour(juce::Colours::black.withAlpha(0.6f)); g.fillEllipse(x-r-2,y-r-1,2*r+4,2*r+4);
        g.setGradientFill({juce::Colour(0xffb9bbbf),x-r,y-r,juce::Colour(0xff2e3033),x+r,y+r,false}); g.fillEllipse(x-r,y-r,2*r,2*r);
        g.setColour(juce::Colour(0xff111213)); g.drawLine(x-r*0.55f,y,x+r*0.55f,y,r*0.28f); g.drawLine(x,y-r*0.55f,x,y+r*0.55f,r*0.28f);
    }
    static void metal(juce::Graphics& g,juce::Rectangle<int> a,juce::Colour c,bool vertical){
        g.setGradientFill({c.brighter(0.2f),float(a.getX()),float(a.getY()),c.darker(0.3f),float(a.getRight()),float(a.getBottom()),false}); g.fillRoundedRectangle(a.toFloat(),5);
        juce::Random r(a.getX()*31+a.getY());
        for(int i=0,n=a.getWidth()*a.getHeight()/90;i<n;++i){
            float px=a.getX()+r.nextFloat()*a.getWidth(), py=a.getY()+r.nextFloat()*a.getHeight(), len=6+r.nextFloat()*30;
            g.setColour((r.nextBool()?juce::Colours::white:juce::Colours::black).withAlpha(0.05f));
            if(vertical) g.fillRect(px,py,1.0f,juce::jmin(len,a.getBottom()-py)); else g.fillRect(px,py,juce::jmin(len,a.getRight()-px),1.0f);
        }
        g.setColour(juce::Colours::black); g.drawRoundedRectangle(a.toFloat(),5,2);
        g.setColour(juce::Colours::white.withAlpha(0.18f)); g.drawRoundedRectangle(a.toFloat().reduced(2),4,1);
    }
    static void logo(juce::Graphics& g,float x,float y,float s){ // monograma WTR propio
        juce::Path p; p.startNewSubPath(0,0); p.lineTo(14,40); p.lineTo(27,12); p.lineTo(40,40); p.lineTo(54,0); p.lineTo(84,0); p.quadraticTo(96,12,80,22); p.lineTo(94,40);
        g.setGradientFill({juce::Colour(0xfff4f4f4),x,y,juce::Colour(0xff6c6e72),x,y+40*s,false});
        g.strokePath(p,juce::PathStrokeType(7.0f),juce::AffineTransform::scale(s).translated(x,y));
    }
    void makeBackground(){
        bg=juce::Image(juce::Image::ARGB,W,H,true); juce::Graphics g(bg);
        g.fillAll(juce::Colour(0xff070707));
        metal(g,{20,20,1496,90},juce::Colour(0xff222326),false); metal(g,{10,126,1516,800},juce::Colour(0xff8b8d91),false);
        metal(g,{10,934,1516,80},juce::Colour(0xff232427),false);
        for(int x:{42,1494}){ screw(g,float(x),48,11); screw(g,float(x),84,11); screw(g,float(x),955,11); screw(g,float(x),992,11); }
        logo(g,80,46,0.95f); g.setColour(juce::Colour(0xff55575b)); g.fillRect(200,38,2,54); g.fillRect(640,38,2,54); g.fillRect(1040,38,2,54);
        g.setColour(juce::Colour(0xffe4e2db)); g.setFont(fnt(38)); g.drawText("WTR VOCAL",225,35,380,58,juce::Justification::centredLeft);
        metal(g,{46,136,122,780},juce::Colour(0xff2a2b2e),true); metal(g,{1368,136,122,780},juce::Colour(0xffc6c7c9),true);
        const juce::uint32 faces[7]={0xff242528,0xffc9bea6,0xff2b2d31,0xff232325,0xff2b3a4f,0xff2b3a4f,0xff242528};
        const char* big[7]={"WTR\u00b7EQ","6050","4000","LEVEL","DE-ESS","DE-ESS","WTR\u00b7EQ"};
        const char* sub[7]={"PARAMETRIC  I","CHANNEL STRIP","CONSOLE","VOCAL RIDER","STAGE  1","STAGE  2","PARAMETRIC  II"};
        for(int i=0;i<7;++i){
            juce::Rectangle<int> r(mx(i),136,162,780); metal(g,r,juce::Colour(faces[i]),true);
            auto ink=i==1?juce::Colour(0xff17150f):juce::Colour(0xfff0eee6);
            g.setColour(i==0||i==6?juce::Colour(0xffffb52e):ink); g.setFont(fnt(30));
            g.drawText(juce::String::fromUTF8(big[i]),r.getX(),166,162,34,juce::Justification::centred);
            g.setColour(ink); g.setFont(fnt(14)); g.drawText(sub[i],r.getX(),202,162,20,juce::Justification::centred);
            for(int sx:{r.getX()+16,r.getRight()-16}){ screw(g,float(sx),152,8); screw(g,float(sx),900,8); }
        }
        screw(g,107,154,8); screw(g,1429,154,8);
        g.setFont(fnt(22)); g.setColour(juce::Colour(0xffe4e2db)); g.drawText("INPUT",46,190,122,30,juce::Justification::centred);
        g.setColour(juce::Colour(0xff121212)); g.drawText("OUTPUT",1368,190,122,30,juce::Justification::centred);
        juce::Path wave; wave.startNewSubPath(90,974); const float wv[]={0,-10,16,-26,30,-18,8,0};
        for(int i=0;i<8;++i) wave.lineTo(102+i*9.0f,974+wv[i]); g.setColour(juce::Colour(0xffa9a9a6)); g.strokePath(wave,juce::PathStrokeType(2));
        g.setFont(fnt(24,false)); g.drawText("WTR RECORDS",195,958,260,32,juce::Justification::centredLeft);
        g.drawText("V O C A L   M I X I N G   C O N S O L E",520,958,500,32,juce::Justification::centred);
        g.fillRect(440,974,70,1); g.fillRect(1030,974,70,1); logo(g,1350,954,1.1f);
    }
    void ladder(juce::Graphics& g,int x,float peak){
        float d=juce::Decibels::gainToDecibels(peak,-60.0f);
        g.setColour(juce::Colour(0xff050505)); g.fillRoundedRectangle(float(x-6),426,44,394,5);
        for(int i=0;i<30;++i){ float lv=-58+i*2.0f; auto c=lv>-4?juce::Colour(0xffff4030):lv>-14?juce::Colour(0xffffc41f):juce::Colour(0xff4be03a);
            g.setColour(d>lv?c:c.withAlpha(0.13f)); g.fillRect(x,804-i*13,32,9); }
        g.setColour(x<700?juce::Colour(0xffd8d6cf):juce::Colour(0xff161616)); g.setFont(fnt(13));
        for(int v:{0,-6,-12,-18,-24,-36,-48}) g.drawText(juce::String(v),x+40,804-int((v+58)/2.0f*13)-4,30,16,juce::Justification::centredLeft);
    }
    void paint(juce::Graphics& g) override {
        g.drawImageAt(bg,0,0);
        ladder(g,70,in); ladder(g,1390,out);
        // vúmetro de aguja: reducción de ganancia del strip
        juce::Rectangle<float> v(float(mx(1)+14),230,134,104);
        g.setColour(juce::Colour(0xff0c0b09)); g.fillRoundedRectangle(v,6);
        auto f=v.reduced(7); g.setGradientFill({juce::Colour(0xfffff0b8),f.getCentreX(),f.getBottom(),juce::Colour(0xffd9a340),f.getX(),f.getY(),true}); g.fillRoundedRectangle(f,3);
        float cx=f.getCentreX(), cy=f.getBottom()+12;
        g.setColour(juce::Colour(0xff2a1d08));
        for(int i=0;i<=10;++i){ float t=-0.8f+i*0.16f; g.drawLine(cx+std::sin(t)*72,cy-std::cos(t)*72,cx+std::sin(t)*82,cy-std::cos(t)*82,1.4f); }
        g.setFont(fnt(11)); g.drawText("GAIN REDUCTION",f.toNearestInt().removeFromBottom(30),juce::Justification::centred);
        float t=0.8f-1.6f*juce::jlimit(0.0f,1.0f,-gr/20.0f);
        g.setColour(juce::Colour(0xff8a1008)); g.drawLine(cx,f.getBottom(),cx+std::sin(t)*76,cy-std::cos(t)*76,2.2f);
        for(int d=0;d<2;++d){ float val=d==0?gr1:gr2; int x=mx(4+d)+21;
            g.setColour(juce::Colour(0xffeceae3)); g.setFont(fnt(13)); g.drawText("ATTEN",x,655,120,18,juce::Justification::centred);
            for(int i=0;i<10;++i){ g.setColour(juce::Colour(0xffffb52e).withAlpha(-val>i*1.5f+0.2f?1.0f:0.13f)); g.fillRect(x+i*12,682,9,18); } }
    }
};

struct WtrEditor : juce::AudioProcessorEditor, juce::Timer {
    RackLook look; UiData& ui; Rack rack;
    WtrEditor(juce::AudioProcessor& p,APVTS& s,UiData& u) : AudioProcessorEditor(p), ui(u), rack(s,u) {
        setLookAndFeel(&look); rack.setSize(Rack::W,Rack::H); addAndMakeVisible(rack); sendLookAndFeelChange();
        setResizable(true,true); setResizeLimits(768,512,2304,1536); getConstrainer()->setFixedAspectRatio(1.5);
        setSize(1152,768); startTimerHz(30);
    }
    ~WtrEditor() override { setLookAndFeel(nullptr); }
    void resized() override { rack.setTransform(juce::AffineTransform::scale(getWidth()/float(Rack::W))); }
    void timerCallback() override {
        rack.in=juce::jmax(ui.inPk.exchange(0),rack.in*0.85f); rack.out=juce::jmax(ui.outPk.exchange(0),rack.out*0.85f);
        rack.gr=ui.grStrip; rack.gr1=ui.grDe1; rack.gr2=ui.grDe2; rack.repaint();
    }
};
