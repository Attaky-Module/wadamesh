// SPDX-License-Identifier: GPL-3.0-or-later
// Attaky Mesh Series: own settings partition and Bluetooth address next to Meshtastic.
// Build: g++ -std=c++17 -I test/attaky_flash_fakes -o /tmp/test_attaky_shared_flash test/test_attaky_shared_flash.cpp
#include <stdio.h>
#include <vector>

#include "../variants/attaky_mesh_series/AttakySharedFlash.cpp"

static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)

static std::vector<esp_partition_t> table;

extern "C" const esp_partition_t* __real_esp_partition_find_first(esp_partition_type_t type,
                                                                  esp_partition_subtype_t subtype, const char* label) {
  for (const esp_partition_t& p : table) {
    if (p.type == type && (subtype == ESP_PARTITION_SUBTYPE_ANY || p.subtype == subtype) &&
        (!label || strcmp(label, p.label) == 0)) return &p;
  }
  return nullptr;
}
extern "C" esp_err_t __real_esp_read_mac(uint8_t* mac, esp_mac_type_t type) {
  const uint8_t base[6] = {1, 2, 3, 4, 5, 0x10};
  memcpy(mac, base, 6);
  if (type == ESP_MAC_WIFI_SOFTAP) mac[0] |= 2;   // as with CONFIG_ESP32S3_UNIVERSAL_MAC_ADDRESSES_TWO
  if (type == ESP_MAC_BT) mac[5] += 1;
  return type >= ESP_MAC_ETH ? -1 : ESP_OK;
}

static uint32_t find(const char* label, int subtype = ESP_PARTITION_SUBTYPE_DATA_NVS, int type = ESP_PARTITION_TYPE_DATA) {
  const esp_partition_t* p = __wrap_esp_partition_find_first(type, subtype, label);
  return p ? p->address : 0;
}
static int macEnd(esp_mac_type_t type) {
  uint8_t mac[6];
  return __wrap_esp_read_mac(mac, type) == ESP_OK ? mac[5] : -1;
}

int main() {
  const esp_partition_t nvs = {nullptr, 1, 2, 0xC20000, 0x10000, "nvs", false};
  const esp_partition_t own = {nullptr, 1, 2, 0xC30000, 0x10000, "wadanvs", false};
  const esp_partition_t files = {nullptr, 1, 0x82, 0xAA0000, 0x180000, "wadafs", false};

  table = {files, nvs};   // our own partition table
  CHECK(find("nvs") == 0xC20000 && find(nullptr) == 0xC20000);
  CHECK(macEnd(ESP_MAC_BT) == 0x11);

  table = {files, nvs, own};   // MeshSwitch
  CHECK(find("nvs") == 0xC30000 && find(nullptr) == 0xC30000);
  const esp_partition_t* p = __wrap_esp_partition_find_first(1, 2, "nvs");
  CHECK(p && strcmp(p->label, "nvs") == 0 && p->size == 0x10000 && p->type == 1 && p->subtype == 2);
  CHECK(strcmp(table[2].label, "wadanvs") == 0);
  CHECK(find(nullptr, 0x82) == 0xAA0000 && find("other") == 0 && find("nvs", 2, 0) == 0);
  CHECK(macEnd(ESP_MAC_BT) == 0x12);
  CHECK(macEnd(ESP_MAC_WIFI_STA) == 0x10 && macEnd(ESP_MAC_WIFI_SOFTAP) == 0x10 && macEnd(ESP_MAC_ETH) == -1);

  printf(fails ? "%d FAILED\n" : "all ok\n", fails);
  return fails != 0;
}
