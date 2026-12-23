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
#include <expected>
#include <memory>
#include <span>
//
#include <picopp/network/WifiConnection.hpp>
#include <seb/io/RingBuffer.hpp>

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

namespace detail {
template <>
class TcpServerInternals<true> final {
    // types
 public:
    static inline constexpr std::size_t buf_size{
#ifdef TCP_BUF_SIZE
        TCP_BUF_SIZE
#else
        2048
#endif
    };

    using Buffer = std::array<::uint8_t, buf_size>;

    enum struct SendErr : std::uint8_t {
        /// A send operation was attempted while the server was in the `done`
        /// state
        ServerDone,
        SendFailed,
    };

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
    explicit TcpServerInternals(WifiConnection const&,
                                ::uint16_t tcp_port) noexcept;

    [[nodiscard]]
    std::expected<void, SendErr> Send(std::span<const std::uint8_t>) noexcept;

    // types
 private:
    struct ServerClientImpl;
    struct PrivateAccesor;
    friend PrivateAccesor;

    // members
 private:
    seb::io::RingBuffer<std::uint8_t, 64> buf_;
    std::unique_ptr<ServerClientImpl> server_;
    bool done_;
};
}  // namespace detail

/// Intended to be publicly used
using TcpServer = pico::net::detail::TcpServerInternals<true>;
#endif
}  // namespace pico::net

#endif  // LIBPICOPP_INCLUDE_PICOPP_NETWORK_TCPSERVER_HPP_
