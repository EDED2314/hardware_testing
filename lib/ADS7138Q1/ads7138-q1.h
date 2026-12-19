#pragma once

#include<cstdint>

struct ADCAddress {
    int pin_id;
};

enum class AdcError {
    NoError,
    I2CError,
    InvalidPinError,
};

struct AdcReadResult {
    uint16_t value;
    AdcError error;
};

AdcReadResult adcAnalogRead(ADCAddress pin);
bool ADS7138Init();

// A channel can also be a GPIO. mode is INPUT or OUTPUT, and adcPinMode turns the channel from analog into digital.
AdcError adcPinMode(ADCAddress pin, uint8_t mode);
AdcError adcDigitalWrite(ADCAddress pin, uint8_t value);
AdcReadResult adcDigitalRead(ADCAddress pin);
