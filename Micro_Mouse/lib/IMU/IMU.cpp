#include <Arduino.h>
#include "IMU.h"

IMU::IMU(MPU6050 &imu) : _imu(imu){}

bool IMU::begin()
{
    
    Serial.println("Initializing MPU...");
    _imu.initialize(); //nwm co to robi
    Serial.println("Testing MPU6050 connection...");
    
    _lastTime = micros();
    _angle=0;
    _offset=0;


    Serial.println("Updating internal sensor offsets...\n");
    _imu.setXAccelOffset(0);   
    _imu.setYAccelOffset(0); 
    _imu.setZAccelOffset(0); 
    _imu.setXGyroOffset(0);  
    _imu.setYGyroOffset(0);  
    _imu.setZGyroOffset(0);  

    Serial.print("\t");
    Serial.print(_imu.getXAccelOffset());
    Serial.print("\t");
    Serial.print(_imu.getYAccelOffset()); 
    Serial.print("\t");
    Serial.print(_imu.getZAccelOffset());
    Serial.print("\t");
    Serial.print(_imu.getXGyroOffset()); 
    Serial.print("\t");
    Serial.print(_imu.getYGyroOffset());
    Serial.print("\t");
    Serial.print(_imu.getZGyroOffset());
    Serial.print("\n");
    Serial.println("Testing MPU6050 connection...");
    return(_imu.testConnection());  
}
void IMU::calibrate(int samples)
{
    _offset=0;
    for(int i=0;i<samples;i++)
    {
        _offset = _offset +_imu.getRotationZ();
        delay(1);
    }
    _offset=_offset/samples;
    _lastTime=micros();
}
void IMU::update()
{
    int16_t gz=_imu.getRotationZ();
    unsigned long now=micros();
    _angle += (gz-_offset)/131 * (now-_lastTime)/1000000.0;
    _lastTime=now;
}
float IMU::getAngle() 
{
    return _angle;
}
void IMU::resetAngle()
{
    _angle=0.0;
}


/*
int IRSensor::read()
{
    int blank=_mcp.read(_channel);
    digitalWrite(_emitter,HIGH);
    delayMicroseconds(250);
    int m=_mcp.read(_channel);    
    digitalWrite(_emitter,LOW);
    
    return m-blank;
}
*/

