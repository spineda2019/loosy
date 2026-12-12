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
#include <type_traits>
//
#include <picopp/GPIO.hpp>  // TODO(SEP): put in folder
#include <picopp/Pin.hpp>   // TODO(SEP): put in folder

namespace pico {

struct Uart final {
    void WriteChar(char) const noexcept;
    void Write(std::string_view) const noexcept;
    char ReadChar() const noexcept;
    std::optional<char> TryReadChar() const noexcept;

    template <pico::pins::UartBus Bus>
    struct Pins final {
        pico::pins::UartPin<Bus>::Tx tx;
        pico::pins::UartPin<Bus>::Rx rx;
    };

    static_assert(
        std::is_trivially_constructible_v<Pins<pico::pins::UartBus::Uart0>>);
    static_assert(
        std::is_trivially_destructible_v<Pins<pico::pins::UartBus::Uart0>>);
    static_assert(
        std::is_trivially_constructible_v<Pins<pico::pins::UartBus::Uart1>>);
    static_assert(
        std::is_trivially_destructible_v<Pins<pico::pins::UartBus::Uart1>>);

    explicit Uart(Pins<pico::pins::UartBus::Uart0>, ::uint baud) noexcept;

    explicit Uart(Pins<pico::pins::UartBus::Uart1>, ::uint baud) noexcept;

 private:
    ::uart_inst_t* uart;
};

static_assert(!std::is_trivially_constructible_v<Uart>);
static_assert(std::is_trivially_destructible_v<Uart>);
}  // namespace pico

#endif  // SRC_PICO_INCLUDE_UART_HPP_
