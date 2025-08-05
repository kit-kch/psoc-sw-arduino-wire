#include "Wire.h"
#include "neorv32.h"
#include "assert.h"

uint8_t TwoWire::_result;

TwoWire Wire;

TwoWire::TwoWire()
{

}

void TwoWire::begin()
{
    assert(neorv32_twi_available());
    setClock(100000);
}

void TwoWire::end()
{
    neorv32_twi_disable();
}

void TwoWire::setClock(uint32_t clk)
{
    // Assume F_CPU = 98304000
    // fSCL = fmain[Hz] / (4 * clock_prescaler * (1 + TWI_CTRL_CDIV))
    // fMain / fSCL = 4 * clk_pre * (1 + clk_div)
    // fMain / (fSCL * 4 * clk_pre) - 1 = clk_div
    if (clk == 100000)
        neorv32_twi_setup(CLK_PRSC_8, 30, 1);
    else if (clk == 400000)
        neorv32_twi_setup(CLK_PRSC_8, 7, 1);
    else if (clk == 10000)
        neorv32_twi_setup(CLK_PRSC_8, 306, 1);
    else if (clk == 1000000)
        neorv32_twi_setup(CLK_PRSC_8, 2, 1);
    else if (clk == 3400000)
        neorv32_twi_setup(CLK_PRSC_2, 3, 1);
    else
    {
        assert(false);
    }
}

void TwoWire::beginTransmission(uint8_t addr)
{
    _result = 0;
    neorv32_twi_generate_start();

    uint8_t data = addr << 1;
    if (neorv32_twi_trans(&data, 0) == 1)
        _result = 2; // NACK on address
}

uint8_t TwoWire::endTransmission()
{
    return endTransmission(1);
}

uint8_t TwoWire::endTransmission(uint8_t stop)
{
    if (stop)
        neorv32_twi_generate_stop();
    else
        neorv32_twi_generate_start();

    return _result;
}

size_t TwoWire::write(uint8_t data)
{
    if (neorv32_twi_trans(&data, 0) == 1 && _result == 0)
        _result = 3; // NACK on data

    return 1;
}

size_t TwoWire::write(const uint8_t* data, size_t length)
{
    for (size_t i = 0; i < length; i++)
        write(data[i]);

    return length;
}