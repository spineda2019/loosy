// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// Wifi.cpp - Network abstraction for the pico w
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <pico/cyw43_arch.h>
//
#include <cstdint>
#include <mutex>
#include <optional>
#include <utility>
//
#include <picopp/network/Wifi.hpp>

#include "picopp/network/WifiConnection.hpp"

namespace pico::net {
namespace {
namespace anon_wifi {
constexpr pico::net::Wifi::Mode wifi_mode{
#ifdef PICOPP_WIFI_AP
    pico::net::Wifi::Mode::AccessPoint
#else
    pico::net::Wifi::Mode::Station
#endif
};

constexpr ::uint32_t RawAuthInt(WifiConnection::AuthType auth_type) noexcept {
    switch (auth_type) {
        case pico::net::WifiConnection::AuthType::Open:
            return CYW43_AUTH_OPEN;
            break;
        case pico::net::WifiConnection::AuthType::Wpa2AesPsk:
            return CYW43_AUTH_WPA2_AES_PSK;
            break;
        case pico::net::WifiConnection::AuthType::Wpa2MixedPsk:
            return CYW43_AUTH_WPA2_MIXED_PSK;
            break;
        case pico::net::WifiConnection::AuthType::Wpa3SaeAesPsk:
            return CYW43_AUTH_WPA3_SAE_AES_PSK;
            break;
        case pico::net::WifiConnection::AuthType::Wpa3Wpa2AesPsk:
            return CYW43_AUTH_WPA3_WPA2_AES_PSK;
            break;
        case pico::net::WifiConnection::AuthType::WpaTkipPsk:
            return CYW43_AUTH_WPA_TKIP_PSK;
            break;
    }

    std::unreachable();
}

}  // namespace anon_wifi
}  // anonymous namespace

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

std::optional<WifiConnection> WifiConnection::Create(Wifi const&,
                                                     Config config) noexcept {
    if (::cyw43_arch_wifi_connect_blocking(
            config.cred.ssid, config.cred.password,
            anon_wifi::RawAuthInt(config.auth))) {
        return std::nullopt;
    } else {
        return WifiConnection{};
    }
}

std::optional<WifiConnection> WifiConnection::Create(
    Wifi const&, Config config, ::uint32_t timeout) noexcept {
    if (::cyw43_arch_wifi_connect_timeout_ms(
            config.cred.ssid, config.cred.password,
            anon_wifi::RawAuthInt(config.auth), timeout)) {
        return std::nullopt;
    } else {
        return WifiConnection{};
    }
}
}  // namespace pico::net
