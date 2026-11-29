// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// main.cpp - Simple blink impl
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <GPIO.hpp>
#include <Uart.hpp>

int main() {
    using Uart1 = pico::Uart<pico::UartBus::Uart1>;
    const Uart1 uart{Uart1::UartTxPin::GP4, Uart1::UartRxPin::GP5, 115200};

    pico::GPIO<pico::Direction::Out> led{pico::Pin::OnBoardLED};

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
