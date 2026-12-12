// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// Uart.hpp - Simple Uart primitives for the pi pico
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef LIBPICOPP_INCLUDE_PICOPP_UART_HPP_
#define LIBPICOPP_INCLUDE_PICOPP_UART_HPP_

#include <hardware/uart.h>
#include <pico/types.h>
//
#include <optional>
#include <string_view>
#include <type_traits>
//
#include <picopp/GPIO.hpp>  // TODO(SEP): put in folder
#include <picopp/Pin.hpp>   // TODO(SEP): put in folder

namespace pico::comm {

struct Uart final {
    void WriteChar(char) const noexcept;
    void Write(std::string_view) const noexcept;
    char ReadChar() const noexcept;
    std::optional<char> TryReadChar() const noexcept;

    template <pico::pins::UartBus Bus>
    struct TxRx final {
        pico::pins::UartPin<Bus>::Tx tx;
        pico::pins::UartPin<Bus>::Rx rx;
    };
    using TxRx0 = TxRx<pico::pins::UartBus::Uart0>;
    using TxRx1 = TxRx<pico::pins::UartBus::Uart1>;

    static_assert(std::is_trivially_constructible_v<TxRx0>);
    static_assert(std::is_trivially_destructible_v<TxRx0>);
    static_assert(std::is_trivially_constructible_v<TxRx1>);
    static_assert(std::is_trivially_destructible_v<TxRx1>);

    explicit Uart(TxRx0, ::uint baud) noexcept;
    explicit Uart(TxRx1, ::uint baud) noexcept;

 private:
    ::uart_inst_t* uart;
};

static_assert(!std::is_trivially_constructible_v<Uart>);
static_assert(std::is_trivially_destructible_v<Uart>);
}  // namespace pico::comm

#endif  // LIBPICOPP_INCLUDE_PICOPP_UART_HPP_
