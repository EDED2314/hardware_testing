#pragma once

#include <Arduino.h>
#include <Wire.h>

inline void i2c_scan(int sda, int scl)
{
	// Scan on a fresh driver. On this Arduino core, probing an address right after a read that nobody
	// answered writes through a null pointer in the I2C interrupt handler (ESP-IDF 5.5 i2c_master_probe
	// leaves the old read state in place). One missing chip was enough to reboot the board every loop.
	Wire.end();

	// Both lines must idle high. The weak pull-downs make a missing pull-up read 0, as a short to ground does.
	pinMode(sda, INPUT_PULLDOWN);
	pinMode(scl, INPUT_PULLDOWN);
	delay(1);
	Serial.printf("Beginning I2C Scan (idle SDA: %d SCL: %d, both must be 1):\n", digitalRead(sda), digitalRead(scl));

	Wire.begin(sda, scl);
	// address 0 is the general call, not a device
	for (int i = 1; i < 127; i++)
	{
		Wire.beginTransmission(i);
		if (!Wire.endTransmission())
		{
			Serial.print("Device found at: 0x");
			Serial.println(i, HEX);
		}
	}
}

// Reads len bytes starting at register reg. Returns false if the device does not answer.
inline bool i2c_read(uint8_t addr, uint8_t reg, uint8_t *buf, uint8_t len)
{
	Wire.beginTransmission(addr);
	Wire.write(reg);
	if (Wire.endTransmission(false) != 0 || Wire.requestFrom(addr, len) != len)
	{
		return false;
	}
	for (uint8_t i = 0; i < len; i++)
	{
		buf[i] = Wire.read();
	}
	return true;
}
