/* basic testing script for launch box ground board bringup */

#include <Arduino.h>
#include <SPI.h>

#include "pins.h"
#include "common/radio_ping.h"

#define WAIT_FOR_SERIAL

#define MCU_TEST
#define ENABLE_SWITCHES
// #define ENABLE_BUZZER

// Attach an antenna first
// #define ENABLE_E22

#ifdef ENABLE_E22
#define E22_FREQ 915.0 // MHz
SX1262 e22 = new Module(SX1262_CS, SX1262_GPIO_1, SX1262_RESET, SX1262_BUSY, SPI);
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

	pinMode(LED_RED_IGNITER_1_ARMED, OUTPUT);
	pinMode(LED_RED_IGNITER_2_ARMED, OUTPUT);
	pinMode(LED_RED_IGNITER_1_CONTINUITY, OUTPUT);
	pinMode(LED_RED_IGNITER_2_CONTINUITY, OUTPUT);

	// pulled down on the board
	pinMode(ARMED_1, INPUT);
	pinMode(ARMED_2, INPUT);
	pinMode(LAUNCH, INPUT);

	pinMode(SX1262_CS, OUTPUT);
	digitalWrite(SX1262_CS, HIGH);

#ifdef ENABLE_E22
	SPI.begin(SPI0_SCK, SPI0_MISO, SPI0_MOSI);
	e22.setRfSwitchPins(SX1262_RX_EN, SX1262_TX_EN);
	radio_begin(e22, "E22", E22_FREQ);
#endif
}

void loop()
{

#ifdef MCU_TEST
	Serial.println("hello world");

	light_state = !light_state;

	digitalWrite(LED_RED_IGNITER_1_ARMED, light_state ? HIGH : LOW);
	digitalWrite(LED_RED_IGNITER_2_ARMED, light_state ? HIGH : LOW);
	digitalWrite(LED_RED_IGNITER_1_CONTINUITY, light_state ? HIGH : LOW);
	digitalWrite(LED_RED_IGNITER_2_CONTINUITY, light_state ? HIGH : LOW);
#endif

#ifdef ENABLE_SWITCHES
	Serial.printf("ARMED_1: %d ARMED_2: %d LAUNCH: %d\n", digitalRead(ARMED_1), digitalRead(ARMED_2), digitalRead(LAUNCH));
#endif

#ifdef ENABLE_BUZZER
	tone(BUZZER, 2700, 200);
#endif

#ifdef ENABLE_E22
	radio_ping(e22, "E22");
#endif

	delay(1000);
}
