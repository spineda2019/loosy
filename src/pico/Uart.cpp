// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// Uart.cpp - Simple Uart primitives for the pi pico
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "include/Uart.hpp"

#include <hardware/gpio.h>
#include <hardware/structs/io_bank0.h>
#include <hardware/uart.h>
#include <pico/types.h>

#include <string_view>

namespace pico {

namespace detail {
UartBase::UartBase(::uart_inst_t* _uart, ::uint tx_pin, ::uint rx_pin,
                   ::uint baud) noexcept
    : uart{_uart} {
    ::uart_init(uart, baud);
    ::gpio_set_function(tx_pin, ::GPIO_FUNC_UART);
    ::gpio_set_function(rx_pin, ::GPIO_FUNC_UART);
}

void UartBase::WriteChar(char c) const noexcept { ::uart_putc(uart, c); }
void UartBase::Write(std::string_view str) const noexcept {
    for (const auto c : str) {
        this->WriteChar(c);
    }
}

char UartBase::ReadChar() const noexcept { return ::uart_getc(uart); }

std::optional<char> UartBase::TryReadChar() const noexcept {
    if (::uart_is_readable(uart)) {
        return this->ReadChar();
    } else {
        return std::nullopt;
    }
}
}  // namespace detail

}  // namespace pico
