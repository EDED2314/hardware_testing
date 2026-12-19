/* basic testing script for launch box receiver board bringup */

#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>

#include "pins.h"
#include "common/i2c_util.h"
#include "common/radio_ping.h"

#define WAIT_FOR_SERIAL

#define MCU_TEST

// Expect 0x40 (TPS25990). It only answers with the 12 V battery connected, because its VDD comes from 12V_VBAT.
// #define I2C_SCAN

// IGN1 and IGN2 read about V_IGN with an igniter connected and about 0 with none
#define ENABLE_SENSE
#define ENABLE_EFUSE

// Attach an antenna first
// #define ENABLE_E22

// Please be careful
// This drives the igniter FETs, the alarm FET and the eFuse enable. Disconnect the igniters first.
#define FIRE_TEST

#ifdef ENABLE_E22
#define E22_FREQ 915.0 // MHz
SX1262 e22 = new Module(SX1262_CS, SX1262_GPIO_1, SX1262_RESET, SX1262_BUSY, SPI);
#endif

#ifdef ENABLE_SENSE
// Bench calibration, true / reported: with 12.00 V on VSYS (meter and eFuse VIN) the test reported 10.77 V.
// The divider node itself sits low (1.089 V on the meter, 200k/22k should give 1.19 V), so the error is on
// the board and this only scales the readings to match. Measure again if the dividers change.
#define SENSE_SCALE (12.00 / 10.77)
#endif

#ifdef ENABLE_EFUSE
#define TPS25990_ADDR 0x40
#define EFUSE_NO_ANSWER "eFuse: FAILED, no answer at 0x40 (it needs the 12 V battery)"

// PMBus words come low byte first. Returns -1 if the eFuse does not answer.
static int pmbus_word(uint8_t cmd)
{
	uint8_t b[2];
	return i2c_read(TPS25990_ADDR, cmd, b, 2) ? b[0] | (b[1] << 8) : -1;
}
#endif

#ifdef FIRE_TEST
#define FIRE_PULSE_MS 1000
#define FIRE_ALARM_PULSE_MS 10000
#define FIRE_COMMANDS "Type one of: ARM, DISARM, FIRE1, FIRE2, ALARM"

static void pulse(uint8_t pin, const char *name)
{
	Serial.printf("%s high for %d ms\n", name, FIRE_PULSE_MS);
	digitalWrite(pin, HIGH);
	delay(FIRE_PULSE_MS);
	digitalWrite(pin, LOW);
	Serial.printf("%s low\n", name);
}

static void BLINK_ALARM(uint8_t pin, const char *name)
{
	Serial.printf("%s high for %d ms\n", name, FIRE_ALARM_PULSE_MS);
	digitalWrite(pin, HIGH);
	delay(FIRE_ALARM_PULSE_MS);
	digitalWrite(pin, LOW);
	Serial.printf("%s low\n", name);
}
#endif

#ifdef MCU_TEST
bool light_state = false;
#endif

void setup()
{
	// Safe state before anything else: FETs off, eFuse off. Only FIRE_TEST drives these high.
	pinMode(FIRE_1, OUTPUT);
	digitalWrite(FIRE_1, LOW);
	pinMode(FIRE_2, OUTPUT);
	digitalWrite(FIRE_2, LOW);
	pinMode(ALARM, OUTPUT);
	digitalWrite(ALARM, LOW);
	pinMode(VBAT_ENABLE, OUTPUT);
	digitalWrite(VBAT_ENABLE, LOW);

	Serial.begin(9600);

	Serial.println("HELLO");

#ifdef WAIT_FOR_SERIAL
	while (!Serial)
	{
	};
	Serial.println("Serial ready");
#endif

	delay(1000);

	Wire.begin(I2C_SDA, I2C_SCL);

	pinMode(LED_RED, OUTPUT);
	pinMode(LED_ORANGE, OUTPUT);
	pinMode(LED_GREEN, OUTPUT);
	pinMode(LED_BLUE, OUTPUT);
	pinMode(CONTINUITY_1_LED, OUTPUT);
	pinMode(CONTINUITY_2_LED, OUTPUT);

	pinMode(SX1262_CS, OUTPUT);
	digitalWrite(SX1262_CS, HIGH);

#ifdef ENABLE_EFUSE
	// pulled up on the board
	pinMode(PG, INPUT);
	pinMode(NFAULT, INPUT);
	pinMode(SMBUS_ALERT, INPUT);

	uint8_t model[10] = {0}; // MFR_MODEL is a length byte followed by 8 characters
	if (i2c_read(TPS25990_ADDR, 0x9A, model, 9))
	{
		Serial.printf("eFuse MFR_MODEL: %s (expect TPS25990)\n", (char *)&model[1]);
	}
	else
	{
		Serial.println(EFUSE_NO_ANSWER);
	}
#endif

#ifdef ENABLE_E22
	SPI.begin(SPI0_SCK, SPI0_MISO, SPI0_MOSI);
	e22.setRfSwitchPins(SX1262_RX_EN, SX1262_TX_EN);
	radio_begin(e22, "E22", E22_FREQ);
#endif

#ifdef FIRE_TEST
	Serial.println("FIRE_TEST is on: this board can fire igniters. Igniters must be disconnected.");
	Serial.println(FIRE_COMMANDS);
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
	digitalWrite(CONTINUITY_1_LED, light_state ? HIGH : LOW);
	digitalWrite(CONTINUITY_2_LED, light_state ? HIGH : LOW);
#endif

#ifdef I2C_SCAN
	i2c_scan(I2C_SDA, I2C_SCL);
#endif

#ifdef ENABLE_SENSE
	// 200k over 22k dividers, except 3V3 which is 200k over 26.1k
	Serial.printf("V_IGN: %.2f V IGN1: %.2f V IGN2: %.2f V VSYS: %.2f V 3V3: %.2f V\n",
				  analogReadMilliVolts(VPRYO_SENSE) * 222.0 / 22 / 1000 * SENSE_SCALE,
				  analogReadMilliVolts(IGN1_SENSE) * 222.0 / 22 / 1000 * SENSE_SCALE,
				  analogReadMilliVolts(IGN2_SENSE) * 222.0 / 22 / 1000 * SENSE_SCALE,
				  analogReadMilliVolts(CMP_IN_REG_RAIL) * 222.0 / 22 / 1000 * SENSE_SCALE,
				  analogReadMilliVolts(CMP_OUT_REG_RAIL) * 226.1 / 26.1 / 1000 * SENSE_SCALE);
#endif

#ifdef ENABLE_EFUSE
	int vin = pmbus_word(0x88);	   // READ_VIN
	int vout = pmbus_word(0x8B);   // READ_VOUT
	int iin = pmbus_word(0x89);	   // READ_IIN
	int temp = pmbus_word(0x8D);   // READ_TEMPERATURE_1
	int status = pmbus_word(0x79); // STATUS_WORD
	if (vin < 0 || vout < 0 || iin < 0 || temp < 0 || status < 0)
	{
		Serial.println(EFUSE_NO_ANSWER);
	}
	else
	{
		// Conversions from TPS25990 datasheet Table 8-69. 3650 is RIMON (R34) in ohms.
		Serial.printf("eFuse VIN: %.2f V VOUT: %.2f V IIN: %.2f A Temp: %.1f C STATUS_WORD: 0x%04X\n",
					  vin * 100.0 / 5251,
					  vout * 100.0 / 5251,
					  iin * 1000.0 / (9.538 * 3650),
					  (temp * 100.0 - 32100) / 140,
					  status);
	}
	Serial.printf("PG: %d NFAULT: %d SMBUS_ALERT: %d\n", digitalRead(PG), digitalRead(NFAULT), digitalRead(SMBUS_ALERT));
#endif

#ifdef ENABLE_E22
	radio_ping(e22, "E22");
#endif

#ifdef FIRE_TEST
	// one typed command, one action
	if (Serial.available())
	{
		String cmd = Serial.readStringUntil('\n');
		cmd.trim();

		if (cmd == "ARM")
		{
			digitalWrite(VBAT_ENABLE, HIGH);
			Serial.println("VBAT_ENABLE high: eFuse on, igniter rail is live");
		}
		else if (cmd == "DISARM")
		{
			digitalWrite(VBAT_ENABLE, LOW);
			Serial.println("VBAT_ENABLE low: eFuse off");
		}
		else if (cmd == "FIRE1")
		{
			BLINK_ALARM(FIRE_1, "FIRE_1");
		}
		else if (cmd == "FIRE2")
		{
			BLINK_ALARM(FIRE_2, "FIRE_2");
		}
		else if (cmd == "ALARM")
		{
			BLINK_ALARM(ALARM, "ALARM");
		}
		else
		{
			Serial.println(FIRE_COMMANDS);
		}
	}
#endif

	delay(1000);
}
