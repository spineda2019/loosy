// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// WifiConnection.hpp - Network abstraction for the pico w
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef LIBPICOPP_INCLUDE_PICOPP_NETWORK_WIFICONNECTION_HPP_
#define LIBPICOPP_INCLUDE_PICOPP_NETWORK_WIFICONNECTION_HPP_

#include <cstdint>
#include <optional>
#include <type_traits>
//
#include "Wifi.hpp"

namespace pico::net {
class WifiConnection final {
    // types
 public:
    struct Credentials final {
        char const* ssid;
        char const* password;
    };
    enum struct AuthType : unsigned char {
        Open,
        Wpa2AesPsk,
        Wpa2MixedPsk,
        Wpa3SaeAesPsk,
        Wpa3Wpa2AesPsk,
        WpaTkipPsk,
    };
    struct Config final {
        Credentials cred;
        AuthType auth;
    };

 public:
    static std::optional<WifiConnection> Create(Wifi const&, Config) noexcept;
    static std::optional<WifiConnection> Create(Wifi const&, Config,
                                                ::uint32_t timeout) noexcept;

 private:
    explicit WifiConnection() noexcept = default;
};

static_assert(std::is_trivially_destructible_v<WifiConnection>);
}  // namespace pico::net

#endif  // LIBPICOPP_INCLUDE_PICOPP_NETWORK_WIFICONNECTION_HPP_
