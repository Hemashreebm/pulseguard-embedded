#include "console.h"
#include "check.h"
#include <fstream>
int main() {
    Console c; int sample=500, reads=0;
    std::ofstream trace("examples/events.csv");
    trace<<"time_ms,adc_count,state,reason,read_count\n";
    auto tick=[&](uint32_t t) {
        c.tick(t,[&](){++reads;return sample;});
        trace<<t<<','<<sample<<','<<int(c.state)<<','<<int(c.reason)<<','<<reads<<'\n';
    };
    check(c.state==State::Init,"power-up");
    tick(0); tick(49); check(c.state==State::Normal && reads==1,"50 ms scheduler");
    sample=70; tick(50); check(c.state==State::Warning,"near rail warning");
    sample=1023; tick(100); check(c.reason==Reason::Range,"ADC rail fault");
    sample=500; tick(150); check(c.state==State::Fault,"recovery latched");
    c.button(151,true);c.button(160,false);c.button(165,true);c.button(190,true);
    tick(200); check(c.state==State::Fault,"bounces rejected");
    c.button(201,true);tick(250); check(c.reason==Reason::Reset,"debounced acknowledgment");
    tick(450); check(c.reason==Reason::Late,"sample starvation");
    c.button(451,true);tick(500);check(c.state==State::Fault,"held button cannot auto-clear");
    Console wrap;wrap.tick(UINT32_MAX-30,[]{return 500;});
    wrap.tick(19,[]{return 1;});check(wrap.reason==Reason::Range,"rollover interval");
    Console ring;
    for(int i=0;i<12;++i) ring.tick(50*i,[i](){return i%2 ? 50:500;});
    check(ring.count==8 && ring.history[ring.next].time==200,"bounded ring evicts oldest");
    check(trace.good(),"diagnostic trace");
}
