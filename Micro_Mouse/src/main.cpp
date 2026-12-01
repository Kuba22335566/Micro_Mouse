#include <Arduino.h>
#include <MPU6050_6Axis_MotionApps20.h>
#include"IRSensor.h"

#define POMIARY 100//ilosc pomiarów na pomiar

 IRSensor IR_S1(39,25);
int pomiar=0;
int val=0;

 void setup() {
    Serial.begin(115200);
    IR_S1.begin();


}


void loop() {
    pomiar++;
    val=val + IR_S1.read();
    if(pomiar==POMIARY)
    {
      pomiar=0;
      Serial.println(val/POMIARY);
      val=0;
    }
    delay(1);
}