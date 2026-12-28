#ifndef EMV_READER_H
#define EMV_READER_H

#include <stddef.h>
#include <stdint.h>
#include <Wire.h>
#include "PN532.h"
#include "emv_protocol.h"

class Adafruit_PN532;

#if !defined(LITE_VERSION) && !defined(NO_PN532)
class EMVReader {
    PN532 *_rfid = nullptr;
    Adafruit_PN532 *nfc = nullptr;
    TwoWire *_wire = nullptr; // the PN532's I2C bus (sys_i2c or i2c_bus), I2C modes only
    bool _cancelled = false;
    uint8_t _target = 0;

    bool writeFrame(const emv::Bytes &frame);
    bool readFrame(emv::Bytes &frame, size_t length);
    bool waitReady(uint32_t timeout);
    bool command(const emv::Bytes &cmd, emv::Bytes &response, uint32_t timeout = 2000);
    bool exchange(const emv::Bytes &apdu, emv::Bytes &response);
    bool detect();
    void displayCard(const emv::Card &card);
    void saveCard(const emv::Card &card);

public:
    EMVReader() { setup(); }
    ~EMVReader();
    void setup();
};
#else
class EMVReader {
public:
    EMVReader() {}
    ~EMVReader() = default;
    void setup() {}
};
#endif

#endif