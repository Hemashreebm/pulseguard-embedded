#include <Arduino.h>
#include "console.h"
Console console;
volatile bool buttonEdge=false;
bool pressed=false;
void edge() { buttonEdge=true; }
void setup() {
    Serial.begin(115200);
    pinMode(2,INPUT_PULLUP);
    pinMode(8,OUTPUT); pinMode(9,OUTPUT);
    pressed=digitalRead(2)==LOW;
    attachInterrupt(digitalPinToInterrupt(2),edge,CHANGE);
}
void loop() {
    const uint32_t now=millis();
    noInterrupts(); bool changed=buttonEdge; buttonEdge=false; interrupts();
    if (changed) pressed=digitalRead(2)==LOW;
    console.button(now,pressed);
    Reason previous=console.reason;
    console.tick(now, [](){ return analogRead(A0); });
    digitalWrite(8,console.state==State::Warning);
    digitalWrite(9,console.state==State::Fault);
    if (previous!=console.reason) {
        Serial.print(now); Serial.print(','); Serial.println(static_cast<int>(console.reason));
    }
}
