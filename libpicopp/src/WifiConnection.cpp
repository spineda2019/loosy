// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// WifiConnection.cpp - Wifi abstraction for the pico w
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <picopp/network/WifiConnection.hpp>

namespace {
namespace anon_wifi_connection {

inline constexpr bool pico_w_target{
#ifdef PICOPP_PICO_W
    true
#else
    false
#endif
};

}  // namespace anon_wifi_connection
}  // namespace

static_assert(anon_wifi_connection::pico_w_target,
              "This TU should only be built when targetting the pico W");
