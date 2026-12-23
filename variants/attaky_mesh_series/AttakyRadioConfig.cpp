// SPDX-License-Identifier: GPL-3.0-or-later

#include "AttakyRadioConfig.h"

#include <Preferences.h>
#include <atomic>

#include "AttakyCommModule.h"

namespace {
constexpr const char* kNamespace = "atk_radio";    // shared with the Meshtastic build
constexpr const char* kVariantKey = "pager_var";
constexpr const char* kRegionKey = "wm_region";
constexpr uint8_t kNotLoaded = 0xff;

std::atomic<uint8_t> s_variant{kNotLoaded};
std::atomic<uint8_t> s_region{kNotLoaded};

uint8_t load(const char* key) {
  Preferences prefs;
  if (!prefs.begin(kNamespace, true)) return 0;
  const uint8_t v = prefs.getUChar(key, 0);
  prefs.end();
  return v;
}
bool store(const char* key, uint8_t v) {
  Preferences prefs;
  if (!prefs.begin(kNamespace, false)) return false;
  const bool ok = prefs.putUChar(key, v) == sizeof(uint8_t);
  prefs.end();
  return ok;
}
}  // namespace

uint8_t attakyPagerVariant() {
  uint8_t v = s_variant.load();
  if (v == kNotLoaded) {
    v = load(kVariantKey);
    if (v > ATTAKY_PAGER_1W) v = ATTAKY_PAGER_UNCONFIRMED;
    s_variant.store(v);
  }
  return v;
}

bool attakySetPagerVariant(uint8_t variant) {
  if (variant > ATTAKY_PAGER_1W || !store(kVariantKey, variant)) return false;
  s_variant.store(variant);
  return true;
}

uint8_t attakyPowerRegion() {
  uint8_t v = s_region.load();
  if (v == kNotLoaded) {
    v = load(kRegionKey);
    if (attakyRegionIndex(v) < 0) v = kAttakyRegionUnset;
    s_region.store(v);
  }
  return v;
}

bool attakySetPowerRegion(uint8_t code) {
  if (attakyRegionIndex(code) < 0 || !store(kRegionKey, code)) return false;
  s_region.store(code);
  return true;
}

AttakyTxModule attakyTxModule() {
  if (attakyCommModule() != ATTAKY_MODULE_LORA_GPS_1_9) return ATTAKY_TX_JUNIOR;
  return attakyPagerVariant() == ATTAKY_PAGER_22DBM ? ATTAKY_TX_PAGER_22DBM : ATTAKY_TX_PAGER_1W;
}

int8_t attakyLimitDrive(int8_t drive) {
  return attakyAppliedDrive(attakyTxModule(), attakyPowerRegion(), drive);
}
