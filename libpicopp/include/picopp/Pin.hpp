// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// Pin.cpp - String pin types
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef LIBPICOPP_INCLUDE_PICOPP_PIN_HPP_
#define LIBPICOPP_INCLUDE_PICOPP_PIN_HPP_

#include <pico/types.h>

#include <type_traits>
#include <utility>

namespace pico {
namespace pins {

/// A Gpio pin. The number is NOT the pin number, rather the actual label of the
/// GPIO. For example, GpioPin::Zero is GP0, which is Pin 1
enum struct GpioPin : ::uint {
    Zero = 0,
    One = 1,
    Two = 2,
    Three = 3,
    Four = 4,
    Five = 5,
    Six = 6,
    Seven = 7,
    Eight = 8,
    Nine = 9,
    Ten = 10,
    Eleven = 11,
    Twelve = 12,
    Thirteen = 13,
    Fourteen = 14,
    Fifteen = 15,
    Sixteen = 16,
    Seventeen = 17,
    Eighteen = 18,
    Nineteen = 19,
    Twenty = 20,
    TwentyOne = 21,
    TwentyTwo = 22,
    OnBoardLED = 25,
    TwentySix = 26,
    TwentySeven = 27,
    TwentyEight = 28,
};

enum struct UartBus : bool {
    Uart0 = false,
    Uart1 = true,
};

template <UartBus _>
struct UartPin final {
    enum struct Tx : std::underlying_type_t<GpioPin> {};

    enum struct Rx : std::underlying_type_t<GpioPin> {};
};

template <>
struct UartPin<UartBus::Uart0> final {
    enum struct Tx : std::underlying_type_t<GpioPin> {
        GP0 = std::to_underlying(GpioPin::Zero),
        GP12 = std::to_underlying(GpioPin::Twelve),
        GP16 = std::to_underlying(GpioPin::Sixteen),
    };

    enum struct Rx : std::underlying_type_t<GpioPin> {
        GP1 = std::to_underlying(GpioPin::One),
        GP13 = std::to_underlying(GpioPin::Thirteen),
        GP17 = std::to_underlying(GpioPin::Seventeen),
    };
};

template <>
struct UartPin<UartBus::Uart1> final {
    enum struct Tx : std::underlying_type_t<GpioPin> {
        GP4 = std::to_underlying(GpioPin::Four),
        GP8 = std::to_underlying(GpioPin::Eight),
    };
    enum struct Rx : std::underlying_type_t<GpioPin> {
        GP5 = std::to_underlying(GpioPin::Five),
        GP9 = std::to_underlying(GpioPin::Nine),
    };
};

}  // namespace pins
}  // namespace pico

#endif  // LIBPICOPP_INCLUDE_PICOPP_PIN_HPP_
