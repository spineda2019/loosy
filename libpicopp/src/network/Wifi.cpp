// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// Wifi.cpp - Network abstraction for the pico w
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <pico/cyw43_arch.h>
//
#include <mutex>
#include <optional>
//
#include <picopp/network/Wifi.hpp>

namespace {
namespace anon_wifi {
constexpr pico::net::Wifi::Mode wifi_mode{
#ifdef PICOPP_WIFI_AP
    pico::net::Wifi::Mode::AccessPoint
#else
    pico::net::Wifi::Mode::Station
#endif
};
}  // namespace anon_wifi
}  // anonymous namespace

namespace pico::net {
std::optional<Wifi const&> Wifi::GetSingleton() noexcept {
    static bool success{};
    static std::once_flag flag{};
    std::call_once(
        flag,
        [](bool& init_success) noexcept -> void {
            init_success = false;
            if (::cyw43_arch_init()) {
                return;
            }
            ::cyw43_arch_enable_sta_mode();
            init_success = true;
        },
        success);

    if (success) {
        static constexpr Wifi proof{anon_wifi::wifi_mode};
        return proof;
    } else {
        return std::nullopt;
    }
}
}  // namespace pico::net
