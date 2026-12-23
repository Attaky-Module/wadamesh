// SPDX-License-Identifier: GPL-3.0-or-later
// Attaky Mesh Series: TX power per radio module and region.
// Build: g++ -std=c++17 -I src -I variants/attaky_mesh_series -o /tmp/test_attaky_tx_power test/test_attaky_tx_power.cpp
#include <stdio.h>
#include <fstream>
#include <regex>
#include <set>
#include <string>

#include "AttakyTxPower.h"

static int fails = 0;
#define CHECK(c, ...) do { if (!(c)) { ++fails; printf("line %d: %s ", __LINE__, #c); printf(__VA_ARGS__); printf("\n"); } } while (0)

int main() {
  const AttakyTxModule modules[] = {ATTAKY_TX_JUNIOR, ATTAKY_TX_PAGER_22DBM, ATTAKY_TX_PAGER_1W};

  for (int i = 0; i <= kAttakyMaxDrive - kAttakyMinDrive; ++i) {
    CHECK(kAttakyPager1W[i].drive == kAttakyMaxDrive - i, "row %d", i);
    if (i) CHECK(kAttakyPager1W[i].deci_dbm <= kAttakyPager1W[i - 1].deci_dbm, "row %d", i);
  }

  // Every region, module and stored drive: the output stays within the limit, a lower
  // drive is left alone, and the page has exactly one option showing the output.
  std::set<uint8_t> codes;
  for (int r = -1; r < kAttakyRegionCount; ++r) {
    const uint8_t code = r < 0 ? kAttakyRegionUnset : kAttakyRegions[r].code;
    const int limit = r < 0 ? 10 : kAttakyRegions[r].limit_dbm;
    CHECK(codes.insert(code).second, "code %d twice", code);
    for (AttakyTxModule m : modules) {
      const int8_t max = attakyMaxDrive(m, code);
      CHECK(attakyDriveListed(m, max), "region %d module %d", code, m);
      for (int d = -128; d <= 127; ++d) {
        const int8_t a = attakyAppliedDrive(m, code, d);
        const int deci = m == ATTAKY_TX_PAGER_1W ? kAttakyPager1W[kAttakyMaxDrive - a].deci_dbm : a * 10;
        CHECK(deci <= limit * 10, "region %d module %d drive %d -> %d", code, m, d, a);
        CHECK(a >= -9 && a <= 22, "%d", a);
        if (d >= -9 && d <= max) CHECK(a == d, "drive %d -> %d", d, a);
        int shown = 0;
        for (int o = max; o >= kAttakyMinDrive; --o)
          if (attakyDriveListed(m, (int8_t)o) && attakyOutputDbm(m, o) == attakyOutputDbm(m, a)) ++shown;
        CHECK(shown == 1, "region %d module %d drive %d: %d options", code, m, a, shown);
      }
    }
  }

  // Pager 1W: the drives the Meshtastic build was checked with on the bench board.
  const struct { uint8_t code; int drive, dbm; } w1[] = {
      {1, 22, 30}, {6, 22, 30}, {11, 22, 30}, {3, 15, 27}, {8, 15, 27}, {21, 9, 21}, {7, 9, 21},
      {18, 8, 18}, {4, 8, 18},  {15, 2, 12},  {5, 2, 12},  {2, -1, 9},  {kAttakyRegionUnset, -1, 9}};
  for (const auto& w : w1) {
    CHECK(attakyMaxDrive(ATTAKY_TX_PAGER_1W, w.code) == w.drive, "region %d", w.code);
    CHECK(attakyOutputDbm(ATTAKY_TX_PAGER_1W, w.drive) == w.dbm, "region %d", w.code);
  }
  CHECK(attakyMaxDrive(ATTAKY_TX_JUNIOR, 3) == 22 && attakyMaxDrive(ATTAKY_TX_PAGER_22DBM, 5) == 13, "22 dBm modules");

  // Every community preset in the UI belongs to a region whose band holds it. A preset
  // added upstream that attakyPresetRegion() does not know fails here.
  std::ifstream f("src/ui-touch/UITask.cpp");
  std::string line;
  bool in = false;
  int presets = 0;
  const std::regex row("^\\s*\\{\"([^\"]+)\", ([0-9.]+)f, ");
  while (std::getline(f, line)) {
    if (line.find("k_mesh_radio_presets[k_mesh_radio_preset_count] = {") != std::string::npos) { in = true; continue; }
    if (in && line.find("};") == 0) break;
    std::smatch m;
    if (!in || !std::regex_search(line, m, row)) continue;
    ++presets;
    const float mhz = std::stof(m[2]);
    const uint8_t code = attakyPresetRegion(m[1].str().c_str(), mhz);
    CHECK(code != kAttakyRegionUnset && attakyRegionCovers(code, mhz), "preset %s", m[1].str().c_str());
  }
  CHECK(presets == 21, "%d presets read", presets);
  CHECK(attakyPresetRegion("Japan", 920.8f) == kAttakyRegionUnset, "unknown preset");

  printf("%s\n", fails ? "FAILED" : "test_attaky_tx_power: ok");
  return fails ? 1 : 0;
}
