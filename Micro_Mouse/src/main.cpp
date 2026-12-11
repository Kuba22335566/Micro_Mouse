#include <Arduino.h>
#include"IRSensor.h"
#include<MCP_ADC.h>
//do mpu
#include"IMU.h"
MPU6050 mpu;
IMU imu(mpu);
#define OUTPUT_READABLE_ACCELGYRO //do odczytu
//#define OUTPUT_BINARY_ACCELGYRO //szybsze ale nie mozliwe do odczytu

 void setup() 
 {
   
    Wire.begin();
    Serial.begin(115200);
    imu.begin();
    imu.calibrate(500);
}
void loop() {
  
  imu.update();
  Serial.println(imu.getAngle());
  delay(5);

  

}