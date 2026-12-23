// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <stdint.h>
#include <string.h>

// TX power by radio module and region. No Arduino dependency: host-tested in
// test/test_attaky_tx_power.cpp.
//
// "Drive" is the value written to the SX1262 and stored in tx_power_dbm. On the
// Pager 1W the external amplifier makes the output differ from the drive.

enum AttakyTxModule : uint8_t {
  ATTAKY_TX_JUNIOR = 0,     // Ra-01SH: output = drive
  ATTAKY_TX_PAGER_22DBM,    // E22-900M22S: output = drive
  ATTAKY_TX_PAGER_1W,       // E22-900M30S: measured output below
};

// Same values as the Meshtastic build stores under the same NVS key. The boot
// probe cannot tell the two Pager modules apart, so the user picks one.
enum AttakyPagerVariant : uint8_t {
  ATTAKY_PAGER_UNCONFIRMED = 0,
  ATTAKY_PAGER_22DBM = 1,
  ATTAKY_PAGER_1W = 2,
};

constexpr int8_t kAttakyMinDrive = -9;
constexpr int8_t kAttakyMaxDrive = 22;

// Codes, bands and limits of the Meshtastic region table (LORA_24 left out: not
// an SX1262 band). Codes are stored in NVS: never renumber.
struct AttakyRegion {
  uint8_t code;
  const char* label;
  float mhz_min;
  float mhz_max;
  uint8_t limit_dbm;
};
constexpr uint8_t kAttakyRegionUnset = 0;
constexpr uint8_t kAttakyRegionUS = 1;
constexpr uint8_t kAttakyRegionEU433 = 2;
constexpr uint8_t kAttakyRegionEU868 = 3;
constexpr uint8_t kAttakyRegionANZ = 6;

// Until a region is picked the output stays within the lowest limit of the table.
constexpr uint8_t kAttakyUnsetLimitDbm = 10;

static constexpr AttakyRegion kAttakyRegions[] = {
    {1, "US / Canada", 902.0f, 928.0f, 30},
    {3, "Europe 868", 869.4f, 869.65f, 27},
    {2, "Europe 433", 433.0f, 434.0f, 10},
    {6, "Australia / NZ 915", 915.0f, 928.0f, 30},
    {22, "Australia / NZ 433", 433.05f, 434.79f, 14},
    {11, "New Zealand 865", 864.0f, 868.0f, 36},
    {26, "Brazil 902", 902.0f, 907.5f, 30},
    {4, "China 470", 470.0f, 510.0f, 19},
    {10, "India 865", 865.0f, 867.0f, 30},
    {5, "Japan 920", 920.5f, 923.5f, 13},
    {23, "Kazakhstan 433", 433.075f, 434.775f, 10},
    {24, "Kazakhstan 863", 863.0f, 868.0f, 30},
    {7, "Korea 920", 920.0f, 923.0f, 23},
    {16, "Malaysia 433", 433.0f, 435.0f, 20},
    {17, "Malaysia 919", 919.0f, 924.0f, 27},
    {25, "Nepal 865", 865.0f, 868.0f, 30},
    {19, "Philippines 433", 433.0f, 434.7f, 10},
    {20, "Philippines 868", 868.0f, 869.4f, 14},
    {21, "Philippines 915", 915.0f, 918.0f, 24},
    {9, "Russia 868", 868.7f, 869.2f, 20},
    {18, "Singapore 923", 917.0f, 925.0f, 20},
    {8, "Taiwan 920", 920.0f, 925.0f, 27},
    {12, "Thailand 920", 920.0f, 925.0f, 27},
    {14, "Ukraine 433", 433.0f, 434.7f, 10},
    {15, "Ukraine 868", 868.0f, 868.6f, 14},
};
constexpr int kAttakyRegionCount = sizeof(kAttakyRegions) / sizeof(kAttakyRegions[0]);

inline int attakyRegionIndex(uint8_t code) {
  for (int i = 0; i < kAttakyRegionCount; ++i)
    if (kAttakyRegions[i].code == code) return i;
  return -1;
}
inline uint8_t attakyRegionLimit(uint8_t code) {
  const int i = attakyRegionIndex(code);
  return i < 0 ? kAttakyUnsetLimitDbm : kAttakyRegions[i].limit_dbm;
}
inline bool attakyRegionCovers(uint8_t code, float mhz) {
  const int i = attakyRegionIndex(code);
  return i >= 0 && mhz >= kAttakyRegions[i].mhz_min - 0.0005f && mhz <= kAttakyRegions[i].mhz_max + 0.0005f;
}

// The region a community preset is meant for; unset when a name is not known, so a
// preset added upstream never picks a limit by accident.
inline uint8_t attakyPresetRegion(const char* label, float mhz) {
  auto starts = [label](const char* s) { return strncmp(label, s, strlen(s)) == 0; };
  if (starts("US")) return kAttakyRegionUS;
  if (starts("Australia") || starts("New Zealand") || starts("Brazil")) return kAttakyRegionANZ;
  if (starts("EU 433")) return kAttakyRegionEU433;
  if (attakyRegionCovers(kAttakyRegionEU868, mhz)) return kAttakyRegionEU868;
  return kAttakyRegionUnset;
}

// Pager 1W output per drive in 0.1 dBm, highest first: bench of 2026-12-18, gaps
// interpolated. The top reads 30.5 and counts as the module's nominal 30 dBm.
// "listed" marks the one drive offered for each whole-dBm output.
struct AttakyTxPoint {
  int8_t drive;
  int16_t deci_dbm;
  bool listed;
};
static constexpr AttakyTxPoint kAttakyPager1W[] = {
    {22, 300, true},  {21, 300, false}, {20, 300, false}, {19, 297, false}, {18, 289, true},  {17, 282, true},
    {16, 274, false}, {15, 267, true},  {14, 265, false}, {13, 264, false}, {12, 262, false}, {11, 261, false},
    {10, 259, true},  {9, 209, true},   {8, 184, true},   {7, 175, false},  {6, 169, true},   {5, 163, true},
    {4, 160, false},  {3, 158, false},  {2, 121, true},   {1, 113, true},   {0, 106, false},  {-1, 94, true},
    {-2, 83, true},   {-3, 71, true},   {-4, 60, true},   {-5, 48, true},   {-6, 40, true},   {-7, 32, true},
    {-8, 24, false},  {-9, 16, true},
};
static_assert(sizeof(kAttakyPager1W) / sizeof(kAttakyPager1W[0]) == kAttakyMaxDrive - kAttakyMinDrive + 1,
              "one Pager 1W point per drive");

inline int8_t attakyClampDrive(int drive) {
  return (int8_t)(drive < kAttakyMinDrive ? kAttakyMinDrive : drive > kAttakyMaxDrive ? kAttakyMaxDrive : drive);
}

// Conducted output in whole dBm.
inline int attakyOutputDbm(AttakyTxModule module, int drive) {
  const int8_t d = attakyClampDrive(drive);
  if (module != ATTAKY_TX_PAGER_1W) return d;
  return (kAttakyPager1W[kAttakyMaxDrive - d].deci_dbm + 5) / 10;
}
inline bool attakyDriveListed(AttakyTxModule module, int8_t drive) {
  return module != ATTAKY_TX_PAGER_1W || kAttakyPager1W[kAttakyMaxDrive - drive].listed;
}

// Highest drive whose output stays within the region's limit.
inline int8_t attakyMaxDrive(AttakyTxModule module, uint8_t region) {
  const int limit = attakyRegionLimit(region);
  if (module != ATTAKY_TX_PAGER_1W) return attakyClampDrive(limit);
  for (const AttakyTxPoint& p : kAttakyPager1W)
    if (p.deci_dbm <= limit * 10) return p.drive;
  return kAttakyMinDrive;
}
// What the radio gets for a stored drive. The stored value itself is never changed.
inline int8_t attakyAppliedDrive(AttakyTxModule module, uint8_t region, int drive) {
  const int8_t max = attakyMaxDrive(module, region), d = attakyClampDrive(drive);
  return d < max ? d : max;
}
