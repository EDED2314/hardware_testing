#pragma once

#include <Arduino.h>
#include <RadioLib.h>

// One LoRa setup for every radio in this repo, so any two boards on the same frequency hear each other.
#define PING_BW 125.0	// kHz
#define PING_SF 9
#define PING_CR 7		// 4/7
#define PING_SYNC 0x12	// private LoRa sync word
#define PING_POWER 22	// dBm, full power for both the E22 and the LR2021
#define PING_PREAMBLE 8 // symbols

// The number printed after ok/FAILED is a RadioLib status code:
// https://jgromes.github.io/RadioLib/group__status__codes.html
// -2 means the chip did not answer (SPI, CS, reset or busy wiring). -5 means no TX-done interrupt (DIO wiring).

// Works for SX1262, SX1268 and LR2021, because their begin() takes the same first eight arguments.
// The last one is the TCXO voltage. 0 selects a crystal, which is how the old MIDAS test set up the
// E22-400MM22S (USE_DIO3_TCXO false) and how CAM-Software sets up the LR2021 module (XTAL_MODE 0).
template <typename Radio>
bool radio_begin(Radio &radio, const char *name, float freq_mhz)
{
	// Printed before begin(): RadioLib's LR2021 begin() waits on BUSY with no timeout after it calibrates,
	// so a radio that never finishes hangs here. If this line is the last one printed, that is what happened.
	Serial.printf("[%s] begin at %.1f MHz ... ", name, freq_mhz);
	Serial.flush();
	int16_t state = radio.begin(freq_mhz, PING_BW, PING_SF, PING_CR, PING_SYNC, PING_POWER, PING_PREAMBLE, 0);
	Serial.printf("%s (%d)\n", state == RADIOLIB_ERR_NONE ? "ok" : "FAILED", state);
	return state == RADIOLIB_ERR_NONE;
}

// Sends one packet, then listens for 1 to 2 s. Run it on a second board at the same frequency to see RX lines.
inline void radio_ping(PhysicalLayer &radio, const char *name)
{
	static uint32_t count = 0;
	char msg[40];
	snprintf(msg, sizeof(msg), "PING %lu from %s", (unsigned long)count++, name);
	int16_t state = radio.transmit(msg);
	Serial.printf("[%s] TX \"%s\": %s (%d)\n", name, msg, state == RADIOLIB_ERR_NONE ? "ok" : "FAILED", state);

	uint8_t buf[64] = {0};
	// random length, so two boards running this do not stay in step and transmit over each other forever
	state = radio.receive(buf, sizeof(buf) - 1, 1000 + random(1000));
	if (state == RADIOLIB_ERR_NONE)
	{
		Serial.printf("[%s] RX \"%s\" RSSI %.1f dBm, SNR %.1f dB\n", name, (char *)buf, radio.getRSSI(), radio.getSNR());
	}
	else if (state != RADIOLIB_ERR_RX_TIMEOUT)
	{
		Serial.printf("[%s] RX error %d\n", name, state);
	}
}
