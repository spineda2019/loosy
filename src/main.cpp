// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// main.cpp - Simple blink impl
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <pico/time.h>

#include <cstdint>
#include <optional>
#include <picopp/GPIO.hpp>
#include <picopp/Pin.hpp>
#include <picopp/Uart.hpp>
#include <picopp/network/TcpServer.hpp>

#include "picopp/network/Wifi.hpp"

namespace {
namespace anon_main {
namespace wifi {
constexpr const char* ssid{WIFI_SSID};
constexpr const char* password{WIFI_PASSWD};
}  // namespace wifi
}  // namespace anon_main
}  // anonymous namespace

int main() {
    /*
    constexpr auto uart_bus{pico::pins::UartBus::Uart1};
    using UartPin = pico::pins::UartPin<uart_bus>;
    using TxRx = pico::comm::Uart::TxRx<uart_bus>;

    const pico::comm::Uart uart{TxRx{
                                    .tx = UartPin::Tx::GP4,
                                    .rx = UartPin::Rx::GP5,
                                },
                                115200};
                                */

    pico::GPIO<pico::Direction::Out> status_led{pico::pins::GpioPin::One};

    status_led.Pull(pico::PullDir::High);

    constexpr auto Flip = [](pico::PullDir dir) noexcept -> pico::PullDir {
        switch (dir) {
            case pico::PullDir::High:
                return pico::PullDir::Low;
            case pico::PullDir::Low:
                return pico::PullDir::High;
        }
    };

    ::uint32_t sleep_duration{1000};

    const auto wifi_con{[](::uint32_t& blink_duration) noexcept
                            -> std::optional<pico::net::TcpServer> {
        const auto wifi{pico::net::Wifi::GetSingleton()};

        if (wifi.has_value()) {
            return pico::net::TcpServer::Create(
                {
                    .cred{
                        .ssid = anon_main::wifi::ssid,
                        .password = anon_main::wifi::password,
                    },
                    .timeout{100},
                    .tcp_port = 42420,
                    .auth = pico::net::WifiAuthType::Wpa2AesPsk,
                },
                wifi.value());
        } else {
            blink_duration = 250;
            return std::nullopt;
        }
    }(sleep_duration)};

    if (!wifi_con.has_value()) {
        sleep_duration = 500;
    }

    auto pull{pico::PullDir::High};

    while (true) {
        status_led.Pull(pull);

        pull = Flip(pull);

        ::sleep_ms(sleep_duration);
    }
}
