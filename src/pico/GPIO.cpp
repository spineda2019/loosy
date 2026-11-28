// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// main.cpp - Simple blink impl
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "include/GPIO.hpp"

#include <hardware/gpio.h>

#include <type_traits>
#include <utility>

namespace pico {
namespace detail {
GPIOBase::GPIOBase(Pin _pin) noexcept : pin{_pin} {
    static_assert(std::is_trivially_copy_constructible_v<decltype(pin)>);
    ::gpio_init(std::to_underlying(pin));
}

void GPIOBase::Pull(PullDir pull) const noexcept {
    ::gpio_put(std::to_underlying(pin), std::to_underlying(pull));
}
}  // namespace detail

template <>
GPIO<Direction::Out>::GPIO(Pin _pin) noexcept : pico::detail::GPIOBase{_pin} {
    ::gpio_set_dir(std::to_underlying(pin), std::to_underlying(Direction::Out));
}

template <>
GPIO<Direction::In>::GPIO(Pin _pin) noexcept : pico::detail::GPIOBase{_pin} {
    ::gpio_set_dir(std::to_underlying(pin), std::to_underlying(Direction::In));
}

}  // namespace pico
