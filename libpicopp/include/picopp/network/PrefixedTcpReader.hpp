// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// PrefixedTcpReader.hpp - TcpServer wrapper that speaks length-prefixing
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef LIBPICOPP_INCLUDE_PICOPP_NETWORK_PREFIXEDTCPREADER_HPP_
#define LIBPICOPP_INCLUDE_PICOPP_NETWORK_PREFIXEDTCPREADER_HPP_

#include <array>
#include <cstdint>
#include <span>

#include "TcpServer.hpp"

namespace pico::net {
namespace detail {
template <bool PicoWTarget>
class PrefixedTcpReaderInternals final {
    static_assert(sizeof(PrefixedTcpReaderInternals<PicoWTarget>) == 0,
                  "Type only usable when targeting the Pico W family");
};
}  // namespace detail

#ifdef PICOPP_PICO_W
namespace detail {

template <>
class PrefixedTcpReaderInternals<true> final {
 public:
    std::span<std::uint8_t> Read() noexcept;

 private:
    using Buffer = std::array<std::uint8_t, 1024>;

 private:
    Buffer buf_;
    Buffer::size_type sentinel_;
    pico::net::TcpServer tcp_server_;
};

}  // namespace detail

using PrefixedTcpReader = detail::PrefixedTcpReaderInternals<true>;
#endif

}  // namespace pico::net

#endif  // LIBPICOPP_INCLUDE_PICOPP_NETWORK_PREFIXEDTCPREADER_HPP_
