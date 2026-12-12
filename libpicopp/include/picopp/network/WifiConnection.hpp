// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// WifiConnectionInternals.hpp - Wifi abstraction for the pico w
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef LIBPICOPP_INCLUDE_PICOPP_NETWORK_WIFICONNECTION_HPP_
#define LIBPICOPP_INCLUDE_PICOPP_NETWORK_WIFICONNECTION_HPP_

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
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

struct WifiConfig final {
    WifiCredentials cred;
    std::optional<::uint16_t> timeout;
    ::uint16_t tcp_port;
    WifiMode mode;
    WifiAuthType auth;
};

namespace detail {
template <>
class WifiConnectionInternals<true> final {
    // types
 public:
    struct PreConnectionTag final {};
    static inline constexpr std::size_t buf_size{
#ifdef TCP_BUF_SIZE
        TCP_BUF_SIZE
#else
        2048
#endif
    };
    using Buffer = std::array<::uint8_t, buf_size>;

    // [special] member functions
 public:
    ~WifiConnectionInternals() noexcept;
    WifiConnectionInternals(WifiConnectionInternals&&) noexcept;
    WifiConnectionInternals& operator=(WifiConnectionInternals&&) noexcept;
    WifiConnectionInternals(WifiConnectionInternals const&) =
        delete ("Wifi ownership cannot be copied");
    WifiConnectionInternals& operator=(WifiConnectionInternals const&) =
        delete ("Wifi ownership cannot be copied");

    static std::optional<WifiConnectionInternals> Create(WifiConfig) noexcept;

    // types
 private:
    struct ServerClientImpl;

    // [special] member functions
 private:
    explicit WifiConnectionInternals(::uint16_t tcp_port) noexcept;

    // members
 private:
    Buffer buf_;
    std::unique_ptr<ServerClientImpl> server_client_;
};
}  // namespace detail

/// Intended to be publicly used
using WifiConnection = pico::net::detail::WifiConnectionInternals<true>;
#endif
}  // namespace pico::net

#endif  // LIBPICOPP_INCLUDE_PICOPP_NETWORK_WIFICONNECTION_HPP_
