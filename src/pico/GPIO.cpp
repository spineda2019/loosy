// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// main.cpp - Simple blink impl
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "pico_hal/GPIO.hpp"

#include <hardware/gpio.h>

#include <type_traits>
#include <utility>

GPIO::GPIO(GPIO::Pin _pin, GPIO::Direction _dir) noexcept
    : pin{_pin}, direction{_dir} {
    static_assert(std::is_trivially_copy_constructible_v<GPIO::Pin>);
    static_assert(std::is_trivially_copy_constructible_v<GPIO::Direction>);
    ::gpio_init(std::to_underlying(pin));
    ::gpio_set_dir(std::to_underlying(pin), std::to_underlying(direction));
}

void GPIO::Pull(GPIO::PullDir pull) noexcept {
    ::gpio_put(std::to_underlying(pin), std::to_underlying(pull));
}
