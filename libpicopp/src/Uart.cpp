// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// Uart.cpp - Simple Uart primitives for the pi pico
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <hardware/gpio.h>
#include <hardware/structs/io_bank0.h>
#include <hardware/uart.h>
#include <pico/types.h>
//
#include <string_view>
#include <utility>
//
#include <picopp/Uart.hpp>

namespace pico {

Uart::Uart(Uart::Pins<pico::pins::UartBus::Uart0> pins, ::uint baud) noexcept
    : uart{uart0} {
    ::uart_init(uart, baud);
    ::gpio_set_function(std::to_underlying(pins.tx), ::GPIO_FUNC_UART);
    ::gpio_set_function(std::to_underlying(pins.rx), ::GPIO_FUNC_UART);
}

Uart::Uart(Uart::Pins<pico::pins::UartBus::Uart1> pins, ::uint baud) noexcept
    : uart{uart0} {
    ::uart_init(uart, baud);
    ::gpio_set_function(std::to_underlying(pins.tx), ::GPIO_FUNC_UART);
    ::gpio_set_function(std::to_underlying(pins.rx), ::GPIO_FUNC_UART);
}

void Uart::WriteChar(char c) const noexcept { ::uart_putc(uart, c); }

void Uart::Write(std::string_view str) const noexcept {
    for (const auto c : str) {
        this->WriteChar(c);
    }
}

char Uart::ReadChar() const noexcept { return ::uart_getc(uart); }

std::optional<char> Uart::TryReadChar() const noexcept {
    if (::uart_is_readable(uart)) {
        return this->ReadChar();
    } else {
        return std::nullopt;
    }
}

}  // namespace pico
