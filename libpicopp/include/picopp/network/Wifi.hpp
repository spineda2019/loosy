// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// Wifi.hpp - Network abstraction for the pico w
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef LIBPICOPP_INCLUDE_PICOPP_NETWORK_WIFI_HPP_
#define LIBPICOPP_INCLUDE_PICOPP_NETWORK_WIFI_HPP_

#include <optional>

namespace pico::net {
/// Singleton object that does system wide setup on the Pico W
class Wifi final {
 public:
    /// A returned nullptr means a catestrophic system wide set up has failed.
    static std::optional<Wifi const&> GetSingleton() noexcept;
    enum struct Mode {
        Station,
        AccessPoint,
    };
    constexpr ~Wifi() noexcept = default;

    // only the Wifi class can construct itself
 private:
    constexpr explicit Wifi() noexcept : mode_{Mode::Station} {}
    constexpr explicit Wifi(Mode mode) noexcept : mode_{mode} {}

    Wifi(Wifi const&) = delete ("Singleton may not be copied");
    Wifi& operator=(Wifi const&) = delete ("Singleton may not be copied");
    Wifi(Wifi&&) = delete ("Singleton may not be moved");
    Wifi& operator=(Wifi&&) = delete ("Singleton may not be moved");

    Mode mode_;
};
}  // namespace pico::net

#endif  // LIBPICOPP_INCLUDE_PICOPP_NETWORK_WIFI_HPP_
