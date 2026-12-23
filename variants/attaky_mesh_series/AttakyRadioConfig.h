// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "AttakyTxPower.h"

// The Pager variant and the region the user picked. Kept in NVS, not with the other
// settings: those can live on an SD card, and both belong to the unit.
uint8_t attakyPagerVariant();
bool attakySetPagerVariant(uint8_t variant);    // false when it could not be stored
uint8_t attakyPowerRegion();
bool attakySetPowerRegion(uint8_t code);

// The module that sets the limits. A Pager not confirmed as 22 dBm counts as 1W.
AttakyTxModule attakyTxModule();
int8_t attakyLimitDrive(int8_t drive);
