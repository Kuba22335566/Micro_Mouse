#include <Arduino.h>
#include"IRSensor.h"

IRSensor::IRSensor(int receiver,int emitter)
{
    _receiver=receiver;
    _emitter=emitter;
}
void IRSensor::begin()
{
    pinMode(_receiver, INPUT);
    pinMode(_emitter,OUTPUT);
    return;
}
int IRSensor::read()
{
    int blank=analogRead(_receiver);
    digitalWrite(_emitter,HIGH);
    delayMicroseconds(250);
    int m=analogRead(_receiver);    
    digitalWrite(_emitter,LOW);
    return m-blank;
}
