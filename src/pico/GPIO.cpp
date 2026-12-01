// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// main.cpp - Simple blink impl
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "include/GPIO.hpp"

#include <hardware/gpio.h>

#include <optional>
#include <type_traits>
#include <utility>

namespace pico {
namespace detail {
GPIOBase::GPIOBase(Pin _pin) noexcept : pin{_pin} {
    static_assert(std::is_trivially_copy_constructible_v<decltype(pin)>);
    ::gpio_init(std::to_underlying(_pin));
}
}  // namespace detail

void GPIO<Direction::Out>::Pull(PullDir pull) const noexcept {
    if (pin.has_value()) {
        ::gpio_put(std::to_underlying(pin.value()), std::to_underlying(pull));
    }
}

GPIO<Direction::Out>::GPIO(Pin _pin) noexcept : pico::detail::GPIOBase{_pin} {
    ::gpio_set_dir(std::to_underlying(_pin),
                   std::to_underlying(Direction::Out));
}

GPIO<Direction::In>::GPIO(Pin _pin) noexcept : pico::detail::GPIOBase{_pin} {
    ::gpio_set_dir(std::to_underlying(_pin), std::to_underlying(Direction::In));
}

std::optional<PullDir> GPIO<Direction::In>::Get() const noexcept {
    if (pin.has_value()) {
        return static_cast<PullDir>(
            ::gpio_get(std::to_underlying(pin.value())));
    } else {
        return std::nullopt;
    }
}

}  // namespace pico
