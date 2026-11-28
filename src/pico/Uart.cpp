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
#include <utility>

namespace pico {
namespace {
constexpr UartRxPin MatchingRx(UartTxPin tx_pin) noexcept {
    switch (tx_pin) {
        case UartTxPin::GP0:
            return UartRxPin::GP1;
            break;
        case UartTxPin::GP4:
            return UartRxPin::GP5;
            break;
        case UartTxPin::GP8:
            return UartRxPin::GP9;
            break;
        case UartTxPin::GP12:
            return UartRxPin::GP13;
            break;
        case UartTxPin::GP16:
            return UartRxPin::GP17;
            break;
    }

    std::unreachable();
}

constexpr ::uart_inst_t* UartInstance(UartTxPin tx_pin) noexcept {
    switch (tx_pin) {
        case UartTxPin::GP0:
        case UartTxPin::GP12:
        case UartTxPin::GP16:
            return uart0;
        case UartTxPin::GP4:
        case UartTxPin::GP8:
            return uart1;
    }

    std::unreachable();
}
}  // anonymous namespace

Uart::Uart(UartTxPin tx_pin, ::uint baud) noexcept
    : uart{UartInstance(tx_pin)} {
    ::uart_init(uart, baud);
    ::gpio_set_function(std::to_underlying(tx_pin), ::GPIO_FUNC_UART);
    ::gpio_set_function(std::to_underlying(MatchingRx(tx_pin)),
                        ::GPIO_FUNC_UART);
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
