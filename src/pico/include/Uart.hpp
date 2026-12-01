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
#include <utility>
//
#include <GPIO.hpp>

namespace pico {

namespace detail {
struct UartBase {
    void WriteChar(char) const noexcept;
    void Write(std::string_view) const noexcept;
    char ReadChar() const noexcept;
    std::optional<char> TryReadChar() const noexcept;

 protected:
    /// I don't like having to have the common ctor use uint, as this erases the
    /// pin invariants enforced by the constrained enums in the specialized UART
    /// types. This is protected to really nail in we only use this internally
    explicit UartBase(::uart_inst_t* _uart, ::uint tx_pin, ::uint rx_pin,
                      ::uint baud) noexcept;

 private:
    ::uart_inst_t* uart;
};
}  // namespace detail

enum struct UartBus : bool {
    Uart0 = false,
    Uart1 = true,
};

template <UartBus _>
struct Uart final : public pico::detail::UartBase {
    static_assert(false, "Usage of unspecialized Uart type");
};

template <>
struct Uart<UartBus::Uart0> final : public pico::detail::UartBase {
    enum struct UartTxPin : ::uint {
        GP0 = std::to_underlying(pico::Pin::Zero),
        GP12 = std::to_underlying(pico::Pin::Twelve),
        GP16 = std::to_underlying(pico::Pin::Sixteen),
    };

    enum struct UartRxPin : ::uint {
        GP1 = std::to_underlying(pico::Pin::One),
        GP13 = std::to_underlying(pico::Pin::Thirteen),
        GP17 = std::to_underlying(pico::Pin::Seventeen),
    };

    explicit Uart(UartTxPin tx_pin, UartRxPin rx_pin, ::uint baud) noexcept
        : pico::detail::UartBase{uart0, std::to_underlying(tx_pin),
                                 std::to_underlying(rx_pin), baud} {}
};

template <>
struct Uart<UartBus::Uart1> final : public pico::detail::UartBase {
    enum struct UartTxPin : ::uint {
        GP4 = std::to_underlying(pico::Pin::Four),
        GP8 = std::to_underlying(pico::Pin::Eight),
    };

    enum struct UartRxPin : ::uint {
        GP5 = std::to_underlying(pico::Pin::Five),
        GP9 = std::to_underlying(pico::Pin::Nine),
    };

    explicit Uart(UartTxPin tx_pin, UartRxPin rx_pin, ::uint baud) noexcept
        : pico::detail::UartBase{uart1, std::to_underlying(tx_pin),
                                 std::to_underlying(rx_pin), baud} {}
};

static_assert(!std::is_trivially_constructible_v<Uart<UartBus::Uart0>>);
static_assert(std::is_trivially_destructible_v<Uart<UartBus::Uart0>>);
static_assert(!std::is_trivially_constructible_v<Uart<UartBus::Uart1>>);
static_assert(std::is_trivially_destructible_v<Uart<UartBus::Uart1>>);
}  // namespace pico

#endif  // SRC_PICO_INCLUDE_UART_HPP_
