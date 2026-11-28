// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// Uart.hpp - Simple Uart primitives for the pi pico
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef SRC_PICO_INCLUDE_UART_HPP_
#define SRC_PICO_INCLUDE_UART_HPP_

#include <hardware/uart.h>
#include <pico/types.h>
//
#include <optional>
#include <string_view>
#include <utility>
//
#include <GPIO.hpp>

namespace pico {
enum struct UartTxPin : ::uint {
    GP0 = std::to_underlying(pico::Pin::Zero),
    GP4 = std::to_underlying(pico::Pin::Four),
    GP8 = std::to_underlying(pico::Pin::Eight),
    GP12 = std::to_underlying(pico::Pin::Twelve),
    GP16 = std::to_underlying(pico::Pin::Sixteen),
};

enum struct UartRxPin : ::uint {
    GP1 = std::to_underlying(pico::Pin::One),
    GP5 = std::to_underlying(pico::Pin::Five),
    GP9 = std::to_underlying(pico::Pin::Nine),
    GP13 = std::to_underlying(pico::Pin::Thirteen),
    GP17 = std::to_underlying(pico::Pin::Seventeen),
};

struct Uart final {
    /// rx automatically computable
    explicit Uart(UartTxPin, ::uint baud) noexcept;

    void WriteChar(char) const noexcept;
    void Write(std::string_view) const noexcept;
    char ReadChar() const noexcept;
    std::optional<char> TryReadChar() const noexcept;

    ::uart_inst_t* uart;
};

static_assert(!std::is_trivially_constructible_v<Uart>);
static_assert(std::is_trivially_destructible_v<Uart>);
}  // namespace pico

#endif  // SRC_PICO_INCLUDE_UART_HPP_
