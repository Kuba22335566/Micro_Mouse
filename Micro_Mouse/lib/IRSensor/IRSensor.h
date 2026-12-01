#ifndef IR_SENSOR_H
#define IR_SENSOR_H

class IRSensor
{
    int _receiver,_emitter;
    public: 
    IRSensor(int receiver,int emitter);
    void begin();
    int read();
    

};
#endif
