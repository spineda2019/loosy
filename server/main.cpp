// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// main.cpp - Simple blink impl
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <pico/stdio.h>
#include <pico/time.h>
//
#include <cstdint>
#include <cstdio>
#include <optional>
//
#include <picopp/GPIO.hpp>
#include <picopp/Pin.hpp>
#include <picopp/Uart.hpp>
#include <picopp/io/Writer.hpp>
#include <picopp/logging/Logger.hpp>
#include <picopp/network/TcpServer.hpp>
#include <picopp/network/Wifi.hpp>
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

    // TODO(SEP): make this in the type somehow
    if (::stdio_init_all()) {
        constexpr pico::log::Logger<::printf> logger{};
        logger.Log("Hello\n");
    }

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

    ::uint32_t sleep_duration{250};

    const std::optional<pico::net::TcpServer> maybe_server{
        pico::net::Wifi::GetSingleton()
            .and_then([&sleep_duration](pico::net::Wifi const& wifi) noexcept
                          -> std::optional<pico::net::WifiConnection> {
                sleep_duration = 500;
                return pico::net::WifiConnection::Create(
                    wifi,
                    {
                        .cred{
                            .ssid = anon_main::wifi::ssid,
                            .password = anon_main::wifi::password,
                        },
                        .auth = pico::net::WifiConnection::AuthType::Wpa2AesPsk,
                    });
            })
            .and_then(
                [&sleep_duration](pico::net::WifiConnection&& con) noexcept
                    -> std::optional<pico::net::TcpServer> {
                    sleep_duration = 1000;
                    return pico::net::TcpServer{con, 42420};
                })};

    if (maybe_server.has_value()) {
        sleep_duration = 2000;
    }

    auto pull{pico::PullDir::High};

    while (true) {
        status_led.Pull(pull);
        pull = Flip(pull);

        for (pico::net::TcpServer const& server : maybe_server) {
            (void)server;
        }

        ::sleep_ms(sleep_duration);
    }
}
