// SPDX-License-Identifier: GPL-3.0-or-later

#include <Arduino.h>
#include "target.h"

namespace {
struct BootTrace {
  BootTrace() { set_boot_phase(1); }
} _boot_trace;
}

AttakyMeshSeriesBoard board;

#if defined(P_LORA_SCLK)
  static SPIClass spi;
  RADIO_CLASS radio = new Module(P_LORA_NSS, P_LORA_DIO_1, P_LORA_RESET, P_LORA_BUSY, spi);
#else
  RADIO_CLASS radio = new Module(P_LORA_NSS, P_LORA_DIO_1, P_LORA_RESET, P_LORA_BUSY);
#endif

WRAPPER_CLASS radio_driver(radio, board);

// microSD (CS=IO39, 1.9 module only) shares the LoRa SPI bus begun by radio_init().
SPIClass* attakyMeshSeriesSharedSPI() {
#if defined(P_LORA_SCLK)
  return &spi;
#else
  return nullptr;
#endif
}

static AttakyCommModule s_module = ATTAKY_MODULE_UNKNOWN;

AttakyCommModule attakyCommModule() { return s_module; }
const char* attakyCommModuleName() {
  switch (s_module) {
    case ATTAKY_MODULE_LORA_GPS_1_0: return "LoRa-GPS 1.0";
    case ATTAKY_MODULE_LORA_GPS_1_9: return "LoRa-GPS 1.9";
    default:                         return "unknown";
  }
}
bool attakyModuleHasSdSlot() { return s_module == ATTAKY_MODULE_LORA_GPS_1_9; }
bool attakyModuleHasSound()  { return s_module == ATTAKY_MODULE_LORA_GPS_1_9; }
float attakyRadioTcxoVoltage() { return s_module == ATTAKY_MODULE_LORA_GPS_1_9 ? 1.8f : 0.0f; }
uint32_t attakyRadioRxenPin()  { return s_module == ATTAKY_MODULE_LORA_GPS_1_9 ? 15 : RADIOLIB_NC; }

// Crystal-first probe. A plain begin() with TCXO 0 V either succeeds (1.0
// module: crystal oscillator starts) or fails to start the oscillator, which
// RadioLib reports as -707/-706 (1.9 module: its TCXO is unpowered). Any other
// result (-2 chip not found, ...) decides nothing; std_init() then fails the
// same way it always has and the boot halts on the radio error screen.
static void probeCommModule() {
#if defined(P_LORA_SCLK)
  spi.begin(P_LORA_SCLK, P_LORA_MISO, P_LORA_MOSI);
#endif
  s_module = ATTAKY_MODULE_UNKNOWN;
  const int st = radio.begin(LORA_FREQ, LORA_BW, LORA_SF, 5, RADIOLIB_SX126X_SYNC_WORD_PRIVATE,
                             LORA_TX_POWER, 16, 0.0f, false);
  if (st == RADIOLIB_ERR_NONE) {
    s_module = ATTAKY_MODULE_LORA_GPS_1_0;
  } else if (st == RADIOLIB_ERR_SPI_CMD_FAILED || st == RADIOLIB_ERR_SPI_CMD_INVALID) {
    s_module = ATTAKY_MODULE_LORA_GPS_1_9;
  }
  Serial.printf("[BOOT] module probe: crystal begin=%d -> %s\n", st, attakyCommModuleName());
}

ESP32RTCClock fallback_clock;
ClockFloorRTC        rtc_clock(fallback_clock);

#if ENV_INCLUDE_GPS
  #include <helpers/sensors/MicroNMEALocationProvider.h>
  NmeaGpsDriver gps_driver(Serial1);
  MicroNMEALocationProvider nmea(gps_driver, &rtc_clock);
  EnvironmentSensorManager sensors = EnvironmentSensorManager(nmea);
#else
  EnvironmentSensorManager sensors;
#endif

#ifdef DISPLAY_CLASS
  DISPLAY_CLASS display(NULL);
  MomentaryButton user_btn(PIN_USER_BTN, 1000, true);
#endif

// std_init() re-runs begin() (it resets the chip first) with the TCXO voltage and
// RXEN pin of s_module, then applies the shared radio settings.
static bool startRadio() {
#if defined(P_LORA_SCLK)
  return radio.std_init(&spi);
#else
  return radio.std_init();
#endif
}

bool radio_init() {
  fallback_clock.begin();
  rtc_clock.begin(Wire);

  probeCommModule();
  if (!startRadio()) return false;

  // -707/-706 are generic command errors, so one glitch can make the probe take a
  // crystal module for a 1.9. std_init() then still starts it, through the driver's
  // own fallback from TCXO to crystal. Go by the oscillator that really runs.
  if (radio.tcxoVoltage <= 0.0f && s_module != ATTAKY_MODULE_LORA_GPS_1_0) {
    Serial.printf("[BOOT] module probe: running on a crystal, %s -> LoRa-GPS 1.0\n", attakyCommModuleName());
    const bool rxen_used = s_module == ATTAKY_MODULE_LORA_GPS_1_9;
    s_module = ATTAKY_MODULE_LORA_GPS_1_0;
    if (rxen_used) {
      pinMode(15, INPUT);    // RXEN exists on the 1.9 module only
      return startRadio();
    }
  }
  return true;
}

mesh::LocalIdentity radio_new_identity() {
  RadioNoiseListener rng(radio);
  return mesh::LocalIdentity(&rng);
}
