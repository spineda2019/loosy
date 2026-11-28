// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// main.cpp - Simple blink impl
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <pico/time.h>
//
#include <cstdint>
//
#include <GPIO.hpp>

int main() {
    pico::GPIO<pico::Direction::Out> led{pico::Pin::OnBoardLED};
    pico::GPIO<pico::Direction::Out> blink{pico::Pin::Zero};

    led.Pull(pico::PullDir::High);

    constexpr ::uint32_t blink_interval{250};
    constexpr auto Flip = [](pico::PullDir dir) noexcept -> pico::PullDir {
        switch (dir) {
            case pico::PullDir::High:
                return pico::PullDir::Low;
            case pico::PullDir::Low:
                return pico::PullDir::High;
        }
    };

    pico::PullDir pull{pico::PullDir::Low};
    while (true) {
        ::sleep_ms(blink_interval);
        pull = Flip(pull);
        blink.Pull(pull);
    }
}
