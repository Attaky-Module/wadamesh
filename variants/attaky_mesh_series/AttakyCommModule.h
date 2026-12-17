// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <stdint.h>
#include <SPI.h>

// ---- Communication module, detected at boot by radio_init() ----
// One firmware serves both stacks:
//   LoRa-GPS 1.0 ("Junior"): Ra-01SH, SX1262 clocked by a 32 MHz crystal;
//                            no microSD, no buzzer, no vibration motor.
//   LoRa-GPS 1.9 ("Pager") : E22-900M30S, SX1262 clocked by a TCXO on DIO3 (1.8 V),
//                            RXEN on IO15, microSD (CS IO39) on the LoRa SPI bus,
//                            piezo on IO40, vibration motor on AW9523 0x59 P14.
// The probe tries the crystal FIRST, so a 1.0 module never sees DIO3 driven;
// only a crystal start failure (-707/-706, the known-harmless result on a 1.9
// module) moves on to the TCXO.
enum AttakyCommModule : uint8_t {
  ATTAKY_MODULE_UNKNOWN = 0,   // radio not found (-2 etc.): treated like 1.0 for I/O
  ATTAKY_MODULE_LORA_GPS_1_0,
  ATTAKY_MODULE_LORA_GPS_1_9,
};
AttakyCommModule attakyCommModule();
const char* attakyCommModuleName();
bool attakyModuleHasSdSlot();     // 1.9 only
bool attakyModuleHasSound();      // buzzer + motor: 1.9 only
float attakyRadioTcxoVoltage();   // backs -D SX126X_DIO3_TCXO_VOLTAGE
uint32_t attakyRadioRxenPin();    // backs -D SX126X_RXEN (RADIOLIB_NC on 1.0)
SPIClass* attakyMeshSeriesSharedSPI();

// platformio.ini sets SX126X_DIO3_TCXO_VOLTAGE / SX126X_RXEN to these names; a
// function call cannot be written on the build command line (the shell eats the
// parentheses), so the call lives here. Expanded where std_init() uses them.
#define ATTAKY_RADIO_TCXO_VOLTAGE attakyRadioTcxoVoltage()
#define ATTAKY_RADIO_RXEN_PIN     attakyRadioRxenPin()
