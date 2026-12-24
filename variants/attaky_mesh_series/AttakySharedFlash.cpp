// SPDX-License-Identifier: GPL-3.0-or-later
// MeshSwitch keeps this firmware and Meshtastic in one flash, and its partition table has a second
// settings partition for us. Where that partition exists, everything stored in NVS goes there, so a
// factory reset in one firmware leaves the other alone. On our own partition table nothing changes.
//
// Linked with --wrap=esp_partition_find_first and --wrap=esp_read_mac (platformio.ini), which also
// covers the prebuilt NVS, Wi-Fi and Bluetooth libraries.
#include <esp_mac.h>
#include <esp_partition.h>
#include <string.h>

extern "C" {

const esp_partition_t* __real_esp_partition_find_first(esp_partition_type_t type, esp_partition_subtype_t subtype,
                                                       const char* label);
esp_err_t __real_esp_read_mac(uint8_t* mac, esp_mac_type_t type);

static const esp_partition_t* ownSettings() {
  return __real_esp_partition_find_first(ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_DATA_NVS, "wadanvs");
}

const esp_partition_t* __wrap_esp_partition_find_first(esp_partition_type_t type, esp_partition_subtype_t subtype,
                                                       const char* label) {
  // No label counts too: the Arduino core erases the first NVS partition it finds when NVS is full.
  if (type == ESP_PARTITION_TYPE_DATA && subtype == ESP_PARTITION_SUBTYPE_DATA_NVS &&
      (label == nullptr || strcmp(label, "nvs") == 0)) {
    if (const esp_partition_t* own = ownSettings()) {
      // NVS finds an open partition by the name in here, and its default name is "nvs".
      static esp_partition_t as_nvs;
      esp_partition_t copy = *own;
      strcpy(copy.label, "nvs");
      as_nvs = copy;
      return &as_nvs;
    }
  }
  return __real_esp_partition_find_first(type, subtype, label);
}

// The bonds are separate as well, so a phone has to see two devices: with one address it would offer
// the key of the other firmware and be refused. A chip owns four addresses in a row and this SDK
// uses the first two (Wi-Fi, Bluetooth), so the next one is free.
esp_err_t __wrap_esp_read_mac(uint8_t* mac, esp_mac_type_t type) {
  const esp_err_t err = __real_esp_read_mac(mac, type);
  if (err == ESP_OK && type == ESP_MAC_BT && ownSettings()) mac[5] += 1;
  return err;
}

}  // extern "C"
