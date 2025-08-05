/*
 * Minimal I2C implementation implementing a small part of Arduino Wire API
 * (This class does not derive / implement the Arduino Stream class)
 * API matching AVR Arduino 1.5.0

 * TODO: Timeouts, Interrupt version
 * Implemented by Johannes Pfau, 04/2024
 */

#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdlib>

// Our dumb implementation does blocking byte-wise transfer anyway, so supports any size
#define BUFFER_LENGTH 31
// WIRE_HAS_END means Wire has end()
#define WIRE_HAS_END 1

class TwoWire
{
private:
    static uint8_t _result;

public:
    TwoWire();
    void begin();
    void end();
    void setClock(uint32_t);
    void beginTransmission(uint8_t);
    uint8_t endTransmission(void);
    uint8_t endTransmission(uint8_t);
    size_t write(uint8_t);
    size_t write(const uint8_t *, size_t);
};

extern TwoWire Wire;