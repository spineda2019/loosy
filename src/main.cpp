// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// main.cpp - Simple blink impl
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <picopp/GPIO.hpp>
#include <picopp/Pin.hpp>
#include <picopp/Uart.hpp>
#include <picopp/network/WifiConnection.hpp>

namespace {
namespace anon_main {
namespace wifi {
constexpr const char* ssid{WIFI_SSID};
constexpr const char* password{WIFI_PASSWD};
}  // namespace wifi
}  // namespace anon_main
}  // anonymous namespace

int main() {
    constexpr auto uart_bus{pico::pins::UartBus::Uart1};
    using UartPin = pico::pins::UartPin<uart_bus>;
    using TxRx = pico::comm::Uart::TxRx<uart_bus>;

    const pico::comm::Uart uart{TxRx{
                                    .tx = UartPin::Tx::GP4,
                                    .rx = UartPin::Rx::GP5,
                                },
                                115200};

    pico::GPIO<pico::Direction::Out> led{pico::pins::GpioPin::OnBoardLED};

    constexpr auto Flip = [](pico::PullDir dir) noexcept -> pico::PullDir {
        switch (dir) {
            case pico::PullDir::High:
                return pico::PullDir::Low;
            case pico::PullDir::Low:
                return pico::PullDir::High;
        }
    };

    uart.Write("Hello from pico uart\r\n");

    auto pull{pico::PullDir::High};

    while (true) {
        led.Pull(pull);

        const char letter{uart.ReadChar()};
        uart.Write("You sent: ");
        uart.WriteChar(letter);
        uart.Write("\r\n");

        pull = Flip(pull);
    }
}
