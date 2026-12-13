// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// Logger.hpp - Abstract logger on the pico
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef LIBPICOPP_INCLUDE_PICOPP_LOGGING_LOGGER_HPP_
#define LIBPICOPP_INCLUDE_PICOPP_LOGGING_LOGGER_HPP_

#include <type_traits>
#include <utility>
namespace pico::log {

template <auto Fn>
class Logger final {
 private:
    static inline constexpr bool enable_log{
#ifdef PICOPP_PICO_SERIAL_DEBUG
        true
#else
        false
#endif
    };
 public:
    template <class... Args>
        requires std::is_invocable_r_v<void,          // return type
                                       decltype(Fn),  // the function
                                       char const*,   // the fmt string
                                       Args&&...>     // runtime args
    inline constexpr void Log(char const* fmt, Args&&... args) const {
        // when logging is disabled at comptime, this makes this whole function
        // empty. Since it should be visible to All TUs at comptime as well,
        // should be optimized out
        if constexpr (enable_log) {
            Fn(fmt, std::forward<Args>(args)...);
        }
    }
};
}  // namespace pico::log

#endif  // LIBPICOPP_INCLUDE_PICOPP_LOGGING_LOGGER_HPP_
