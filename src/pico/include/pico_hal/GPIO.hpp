// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// main.cpp - Simple blink impl
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef GPIO_HPP_
#define GPIO_HPP_

#include <pico/types.h>
//
#include <type_traits>

struct GPIO final {
    enum struct Pin : ::uint {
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

    enum struct Direction : bool {
        Out = true,
        In = false,
    };

    enum struct PullDir : bool {
        High = true,
        Low = false,
    };

    explicit GPIO(Pin, Direction) noexcept;
    void Pull(PullDir) noexcept;

    Pin pin;
    Direction direction;
};

static_assert(!std::is_trivially_constructible_v<GPIO>);
static_assert(std::is_trivially_destructible_v<GPIO>);

#endif  // GPIO_HPP_
