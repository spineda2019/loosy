// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// WifiConnection.cpp - Wifi abstraction for the pico w
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <cyw43.h>
#include <cyw43_ll.h>
#include <pico/cyw43_arch.h>
//
#include <cstdint>
#include <mutex>
#include <optional>
#include <utility>
//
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

constexpr ::uint32_t RawAuthInt(pico::net::WifiAuthType auth_type) noexcept {
    switch (auth_type) {
        case pico::net::WifiAuthType::Open:
            return CYW43_AUTH_OPEN;
            break;
        case pico::net::WifiAuthType::Wpa2AesPsk:
            return CYW43_AUTH_WPA2_AES_PSK;
            break;
        case pico::net::WifiAuthType::Wpa2MixedPsk:
            return CYW43_AUTH_WPA2_MIXED_PSK;
            break;
        case pico::net::WifiAuthType::Wpa3SaeAesPsk:
            return CYW43_AUTH_WPA3_SAE_AES_PSK;
            break;
        case pico::net::WifiAuthType::Wpa3Wpa2AesPsk:
            return CYW43_AUTH_WPA3_WPA2_AES_PSK;
            break;
        case pico::net::WifiAuthType::WpaTkipPsk:
            return CYW43_AUTH_WPA_TKIP_PSK;
            break;
    }

    std::unreachable();
}

}  // namespace anon_wifi_connection
}  // namespace

static_assert(anon_wifi_connection::pico_w_target,
              "This TU should only be built when targetting the pico W");

namespace pico::net {
namespace detail {
WifiConnectionInternals<true>::WifiConnectionInternals(
    WifiCredentials cred, WifiAuthType wifi_auth_type) noexcept {
    ::cyw43_arch_wifi_connect_blocking(
        cred.ssid, cred.password,
        anon_wifi_connection::RawAuthInt(wifi_auth_type));
}

WifiConnectionInternals<true>::WifiConnectionInternals(
    WifiConnection::PreConnectionTag) noexcept {}
}  // namespace detail

std::optional<WifiConnection> CreateConnection(
    WifiMode mode, std::optional<::uint32_t> timeout, WifiCredentials cred,
    WifiAuthType auth_type) noexcept {
    static std::once_flag init_flag{};
    static bool success{};
    constexpr auto init = [](WifiMode wifi_mode, bool& rc) noexcept -> void {
        if (::cyw43_arch_init()) {
            rc = false;
        } else {
            switch (wifi_mode) {
                case pico::net::WifiMode::Station:
                    ::cyw43_arch_enable_sta_mode();
                    rc = true;
                    break;
                case pico::net::WifiMode::AccessPoint:
                    // TODO(SEP): Figure this out
                    // ::cyw43_arch_enable_ap_mode();
                    rc = false;
                    break;
            }
        }
    };
    std::call_once(init_flag, init, mode, success);

    if (success) [[likely]] {
        if (timeout.has_value()) {
            if (::cyw43_arch_wifi_connect_timeout_ms(
                    cred.ssid, cred.password,
                    anon_wifi_connection::RawAuthInt(auth_type),
                    timeout.value())) {
                constexpr WifiConnection::PreConnectionTag pre_connection{};
                return std::make_optional<WifiConnection>(pre_connection);
            } else {
                return std::nullopt;
            }
        } else {
            // blocks until connection
            // Copy elision (URVO) should be guaranteed here, and avoid the
            // copy or move ctors. Those are deleted so this will fail to
            // compile if that expected behavior breaks
            return std::make_optional<WifiConnection>(cred, auth_type);
        }
    } else {
        return std::nullopt;
    }
}

}  // namespace pico::net
namespace pico::net::detail {}  // namespace pico::net::detail
