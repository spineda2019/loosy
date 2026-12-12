// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// WifiConnectionInternals.hpp - Wifi abstraction for the pico w
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef LIBPICOPP_INCLUDE_PICOPP_NETWORK_WIFICONNECTION_HPP_
#define LIBPICOPP_INCLUDE_PICOPP_NETWORK_WIFICONNECTION_HPP_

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
namespace detail {
template <>
class WifiConnectionInternals<true> final {};
}  // namespace detail

/// Intended to be publicly used
using WifiConnection = detail::WifiConnectionInternals<true>;
#endif
}  // namespace pico::net

#endif  // LIBPICOPP_INCLUDE_PICOPP_NETWORK_WIFICONNECTION_HPP_
