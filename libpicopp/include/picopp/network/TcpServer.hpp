// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// TcpServerInternals.hpp - Wifi abstraction for the pico w
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef LIBPICOPP_INCLUDE_PICOPP_NETWORK_TCPSERVER_HPP_
#define LIBPICOPP_INCLUDE_PICOPP_NETWORK_TCPSERVER_HPP_

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <picopp/network/Wifi.hpp>

namespace pico::net {
namespace detail {

/// Not intended to be used by outside consumers. Only used for template
/// specialization.
template <bool PicoWTarget>
class TcpServerInternals final {
    static_assert(sizeof(TcpServerInternals<PicoWTarget>) == 0,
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

struct WifiCredentials final {
    char const* ssid;
    char const* password;
};

struct WifiConfig final {
    WifiCredentials cred;
    std::optional<::uint16_t> timeout;
    ::uint16_t tcp_port;
    WifiAuthType auth;
};

namespace detail {
template <>
class TcpServerInternals<true> final {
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
    ~TcpServerInternals() noexcept;
    TcpServerInternals(TcpServerInternals&&) noexcept;
    TcpServerInternals& operator=(TcpServerInternals&&) noexcept;
    TcpServerInternals(TcpServerInternals const&) =
        delete ("Wifi ownership cannot be copied");
    TcpServerInternals& operator=(TcpServerInternals const&) =
        delete ("Wifi ownership cannot be copied");

    /// The passed in `Wifi` singleton serves as a passkey that proves wifi has
    /// been configured on the system.
    static std::optional<TcpServerInternals> Create(WifiConfig,
                                                    Wifi const&) noexcept;

    // types
 private:
    struct ServerClientImpl;

    // [special] member functions
 private:
    explicit TcpServerInternals(::uint16_t tcp_port) noexcept;

    // members
 private:
    Buffer buf_;
    std::unique_ptr<ServerClientImpl> server_;
};
}  // namespace detail

/// Intended to be publicly used
using TcpServer = pico::net::detail::TcpServerInternals<true>;
#endif
}  // namespace pico::net

#endif  // LIBPICOPP_INCLUDE_PICOPP_NETWORK_TCPSERVER_HPP_
