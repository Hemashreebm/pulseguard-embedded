#pragma once
#include <stdint.h>

enum class State { Init, Normal, Warning, Fault };
enum class Reason { Boot, Good, NearLimit, Range, Late, Reset };
struct Event { uint32_t time; Reason reason; };
struct Console {
    State state=State::Init;
    Reason reason=Reason::Boot;
    Event history[8]{};
    unsigned next=0, count=0;
    uint32_t last=0, changed=0;
    bool started=false, raw=false, stable=false, reset=false;

    void transition(uint32_t now, State s, Reason r) {
        if (state==s && reason==r) return;
        state=s; reason=r; history[next]={now,r};
        next=(next+1)%8;
        if (count<8) ++count;
    }
    void button(uint32_t now, bool pressed) {
        if (pressed!=raw) { raw=pressed; changed=now; }
        if (pressed!=stable && now-changed>=30) {
            stable=pressed;
            if (pressed) reset=true;
        }
    }
    template<class Reader> void tick(uint32_t now, Reader read) {
        const uint32_t elapsed=now-last;
        if (started && elapsed<50) return;
        last=now;
        const bool late=started && elapsed>150;
        started=true;
        const int value=read();
        const bool acknowledge=reset;
        reset=false;
        if (late) transition(now,State::Fault,Reason::Late);
        else if (value<25 || value>998) transition(now,State::Fault,Reason::Range);
        else if (state!=State::Fault || acknowledge) {
            if (value<100 || value>920) transition(now,State::Warning,Reason::NearLimit);
            else transition(now,State::Normal,acknowledge ? Reason::Reset : Reason::Good);
        }
    }
};
