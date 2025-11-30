#ifndef EMMV5LIB_H
#define EMMV5LIB_H

#include <Arduino.h>
#include <Stream.h>
#include <stdint.h>
#include <SoftwareSerial.h>

template <typename SerialType>
class EmmV5Lib {
public:

    EmmV5Lib(SerialType& serial, uint8_t addr, long baudrate = 115200);

    void begin();

    void setAddress(uint8_t addr);

    void readSysParams(const char* s);

    void resetCurPosToZero();

    void resetClogProtection();

    void modifyCtrlMode(bool svF, uint8_t ctrl_mode);

    void enableControl(bool state, bool snF);

    void velControl(int16_t vel, uint8_t acc, bool snF);

    void posControl(uint8_t dir, uint16_t vel, uint8_t acc, uint32_t clk, bool raF, bool snF);

    void stopNow(bool snF);

    void synchronousMotion();

    void originSetO(bool svF);

    void modifyOriginParams(bool svF, uint8_t o_mode, uint8_t o_dir, uint16_t o_vel, uint32_t o_tm, uint16_t sl_vel, uint16_t sl_ma, uint16_t sl_ms, bool potF);
    
    void originTriggerReturn(uint8_t o_mode, bool snF);

    void originInterrupt();

    void receiveData(char* hex_data, size_t& len);

    void realTimeLocation();

private:
    SerialType& _serial;
    long _baudrate;
    uint8_t _address;

    void writeCommand(const uint8_t* cmd, size_t length);

    bool sendCommandAndWaitForResponse(const uint8_t* cmd, size_t length);
};

#endif // EMMV5LIB_H