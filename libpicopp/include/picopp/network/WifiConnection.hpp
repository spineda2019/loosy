// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// WifiConnectionInternals.hpp - Wifi abstraction for the pico w
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef LIBPICOPP_INCLUDE_PICOPP_NETWORK_WIFICONNECTION_HPP_
#define LIBPICOPP_INCLUDE_PICOPP_NETWORK_WIFICONNECTION_HPP_

#include <cstdint>
#include <optional>

namespace pico::net {
namespace detail {

/// Not intended to be used by outside consumers. Only used for template
/// specialization.
template <bool PicoWTarget>
class WifiConnectionInternals final {
    static_assert(sizeof(WifiConnectionInternals<PicoWTarget>) == 0,
                  "Type only usable when targeting the Pico W family");
};

}  // namespace detail

#ifdef PICOPP_PICO_W

enum struct WifiAuthType : unsigned char {
    Open,
    Wpa2AesPsk,
    Wpa2MixedPsk,
    Wpa3SaeAesPsk,
    Wpa3Wpa2AesPsk,
    WpaTkipPsk,
};

enum struct WifiMode : bool {
    Station,
    AccessPoint,
};

struct WifiCredentials final {
    char const* ssid;
    char const* password;
};

namespace detail {
template <>
class WifiConnectionInternals<true> final {
 public:
    struct PreConnectionTag final {};

 public:
    explicit WifiConnectionInternals(WifiCredentials, WifiAuthType) noexcept;
    explicit WifiConnectionInternals(PreConnectionTag) noexcept;

    WifiConnectionInternals() =
        delete ("A Wifi connection may not be default constructed");
    WifiConnectionInternals(WifiConnectionInternals&&) =
        delete ("Wifi ownership cannot be shared or copied");
    WifiConnectionInternals(WifiConnectionInternals const&) =
        delete ("Wifi ownership cannot be shared or copied");
    WifiConnectionInternals& operator=(WifiConnectionInternals&&) =
        delete ("Wifi ownership cannot be shared or copied");
    WifiConnectionInternals& operator=(WifiConnectionInternals const&) =
        delete ("Wifi ownership cannot be shared or copied");
    ~WifiConnectionInternals() noexcept = default;

 private:
    // TODO(SEP)
};
}  // namespace detail

/// Intended to be publicly used
using WifiConnection = pico::net::detail::WifiConnectionInternals<true>;

std::optional<WifiConnection> CreateConnection(
    WifiMode, std::optional<::uint32_t> timeout, WifiCredentials,
    WifiAuthType) noexcept;
#endif
}  // namespace pico::net

#endif  // LIBPICOPP_INCLUDE_PICOPP_NETWORK_WIFICONNECTION_HPP_
