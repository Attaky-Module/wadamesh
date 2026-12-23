// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <helpers/radiolib/CustomSX1262Wrapper.h>
#include "AttakyRadioConfig.h"

// Every TX power change (settings page, phone app, web page, commands, backup import)
// goes through radio_driver.setTxPower(), so the region limit is applied here.
class AttakySX1262Wrapper : public CustomSX1262Wrapper {
public:
  using CustomSX1262Wrapper::CustomSX1262Wrapper;
  void setTxPower(int8_t dbm) { CustomSX1262Wrapper::setTxPower(attakyLimitDrive(dbm)); }
};
