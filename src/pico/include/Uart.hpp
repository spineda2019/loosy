// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// Uart.hpp - Simple Uart primitives for the pi pico
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef SRC_PICO_INCLUDE_UART_HPP_
#define SRC_PICO_INCLUDE_UART_HPP_

#include <GPIO.hpp>

namespace pico {
struct Uart final {
    GPIO<Direction::Out> tx;
    GPIO<Direction::In> rx;
};

static_assert(!std::is_trivially_constructible_v<Uart>);
static_assert(std::is_trivially_destructible_v<Uart>);
}  // namespace pico

#endif  // SRC_PICO_INCLUDE_UART_HPP_
