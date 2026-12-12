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

#if 0
    const std::optional<pico::net::WifiConnection> wifi_con{std::nullopt};
#else
    const std::optional<pico::net::WifiConnection> wifi_con{
        pico::net::CreateConnection(pico::net::WifiMode::Station,  //
                                    std::make_optional< ::uint32_t>(100),
                                    pico::net::WifiCredentials{
                                        .ssid = anon_main::wifi::ssid,
                                        .password = anon_main::wifi::password,
                                    },
                                    pico::net::WifiAuthType::Wpa2AesPsk)};
#endif
    auto pull{pico::PullDir::High};
    const ::uint32_t sleep_duration =
        [](bool conn_success) noexcept -> ::uint32_t {
        if (conn_success) {
            return 2'000;
        } else {
            return 200;
        }
    }(wifi_con.has_value());

    while (true) {
        status_led.Pull(pull);

        pull = Flip(pull);

        ::sleep_ms(sleep_duration);
    }
}
