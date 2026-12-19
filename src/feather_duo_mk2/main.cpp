/* basic testing script for feather duo mk2 board bringup */

#include <Arduino.h>
#include <SPI.h>

#include "pins.h"
#include "common/radio_ping.h"

#define WAIT_FOR_SERIAL

#define MCU_TEST
// #define ENABLE_ETHERNET

// Attach antennas first
// #define ENABLE_E22
#define ENABLE_LR2021

#if defined(ENABLE_LR2021) && defined(ENABLE_ETHERNET)
#error "LR2021 and ETHERNET share the second SPI host, enable one at a time (three SPI buses, two SPI hosts, R29-R34 DNP)"
#endif

// The E22 is on the global SPI. spi2 serves whichever of LR2021 or Ethernet is enabled.
SPIClass spi2(HSPI);

#ifdef ENABLE_E22
#define E22_FREQ 430.0 // MHz
SX1268 e22 = new Module(E22_CS, E22_DI01, E22_RESET, E22_BUSY, SPI);
#endif

#ifdef ENABLE_LR2021
#define LR2021_FREQ 915.0 // MHz, the module is the 915 MHz variant
LR2021 lr2021 = new Module(LR2021_CS, LR2021_GPIO9, LR2021_nRST, LR2021_BUSY, spi2);
#endif

#ifdef ENABLE_ETHERNET
#define W5500_VERSIONR 0x0039
#define W5500_PHYCFGR 0x002E

uint8_t w5500_read(uint16_t addr)
{
	spi2.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
	digitalWrite(W5500_CS, LOW);
	spi2.transfer16(addr);
	spi2.transfer(0x00); // control byte: common register block, read, variable length
	uint8_t value = spi2.transfer(0);
	digitalWrite(W5500_CS, HIGH);
	spi2.endTransaction();
	return value;
}
#endif

#ifdef MCU_TEST
bool light_state = false;
#endif

void setup()
{
	Serial.begin(9600);

	Serial.println("HELLO");

#ifdef WAIT_FOR_SERIAL
	while (!Serial)
	{
	};
	Serial.println("Serial ready");
#endif

	delay(1000);

	pinMode(LED_RED, OUTPUT);
	pinMode(LED_ORANGE, OUTPUT);
	pinMode(LED_GREEN, OUTPUT);
	pinMode(LED_BLUE, OUTPUT);

	pinMode(E22_CS, OUTPUT);
	pinMode(LR2021_CS, OUTPUT);
	pinMode(W5500_CS, OUTPUT);

	digitalWrite(E22_CS, HIGH);
	digitalWrite(LR2021_CS, HIGH);
	digitalWrite(W5500_CS, HIGH);

#ifdef ENABLE_ETHERNET
	spi2.begin(W5500_SCK, W5500_MISO, W5500_MOSI);

	pinMode(W5500_INT, INPUT);
	pinMode(W5500_RESET, OUTPUT);
	digitalWrite(W5500_RESET, LOW);
	delay(1);
	digitalWrite(W5500_RESET, HIGH);
	delay(50);

	uint8_t version = w5500_read(W5500_VERSIONR);
	Serial.printf("W5500 version 0x%02X (expect 0x04): %s\n", version, version == 0x04 ? "ok" : "FAILED");
#endif

#ifdef ENABLE_E22
	SPI.begin(E22_SCK, E22_MISO, E22_MOSI);
	e22.setRfSwitchPins(E22_RXEN, E22_TXEN);
	radio_begin(e22, "E22", E22_FREQ);
#endif

#ifdef ENABLE_LR2021
	spi2.begin(LR2021_SCK, LR2021_MISO, LR2021_MOSI);
	lr2021.irqDioNum = 9; // the interrupt comes out on DIO9, as CAM-Software does it
	radio_begin(lr2021, "LR2021", LR2021_FREQ);
#endif
}

void loop()
{

#ifdef MCU_TEST
	Serial.println("hello world");

	light_state = !light_state;

	digitalWrite(LED_RED, light_state ? HIGH : LOW);
	digitalWrite(LED_ORANGE, light_state ? HIGH : LOW);
	digitalWrite(LED_GREEN, light_state ? HIGH : LOW);
	digitalWrite(LED_BLUE, light_state ? HIGH : LOW);
#endif

#ifdef ENABLE_ETHERNET
	// the link needs a cable to a switch and takes a few seconds to come up
	uint8_t phy = w5500_read(W5500_PHYCFGR);
	Serial.printf("Ethernet link %s, %s Mbps, %s duplex (PHYCFGR 0x%02X), W5500_INT: %d\n",
				  phy & 0x01 ? "up" : "down", phy & 0x02 ? "100" : "10", phy & 0x04 ? "full" : "half", phy, digitalRead(W5500_INT));
#endif

#ifdef ENABLE_E22
	radio_ping(e22, "E22");
#endif

#ifdef ENABLE_LR2021
	radio_ping(lr2021, "LR2021");
#endif

	delay(1000);
}
