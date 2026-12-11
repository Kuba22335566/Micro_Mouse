#ifndef MICRO_MOUSE_IMU_H
#define MICRO_MOUSE_IMU_H
#include "I2Cdev.h"
#include "MPU6050.h"





class IMU{
    MPU6050 &_imu;
    unsigned long _lastTime;
    float _offset;
    int _sclPIN;
    int _sdaPIN;
    float _angle;
    
    public:
    IMU(MPU6050 &imu); //konstruktor ofc
    void calibrate(int samples); //poprawa offsetów na podstawie samples pomiarów
    void update(); //korygowanie kąta
    float getAngle(); 
    void resetAngle();
    bool begin();
    
};

#endif //MICRO_MOUSE_IMU_H
