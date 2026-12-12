// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// main.cpp - Simple blink impl
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <hardware/gpio.h>
//
#include <utility>
//
#include "include/picopp/GPIO.hpp"
#include "include/picopp/Pin.hpp"

namespace pico {
template <>
GPIO<Direction::Out>::GPIO(pico::pins::GpioPin _pin) noexcept : pin{_pin} {
    ::gpio_init(std::to_underlying(_pin));
    ::gpio_set_dir(std::to_underlying(_pin), std::to_underlying(dir_));
}

template <>
GPIO<Direction::In>::GPIO(pico::pins::GpioPin _pin) noexcept : pin{_pin} {
    ::gpio_init(std::to_underlying(_pin));
    ::gpio_set_dir(std::to_underlying(_pin), std::to_underlying(dir_));
}

template <>
void GPIO<Direction::Out>::Pull(PullDir pull) const noexcept {
    ::gpio_put(std::to_underlying(pin), std::to_underlying(pull));
}

template <>
PullDir GPIO<Direction::In>::Get() const noexcept {
    return static_cast<PullDir>(::gpio_get(std::to_underlying(pin)));
}

}  // namespace pico
