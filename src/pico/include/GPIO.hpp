// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// main.cpp - Simple blink impl
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef SRC_PICO_INCLUDE_GPIO_HPP_
#define SRC_PICO_INCLUDE_GPIO_HPP_

#include <pico/types.h>
//
#include <optional>
#include <type_traits>

namespace pico {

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

enum struct PullDir : bool {
    High = true,
    Low = false,
};

namespace detail {
struct GPIOBase {
 private:
    GPIOBase(GPIOBase const&) = delete ("Move only type");
    void operator=(GPIOBase const&) = delete ("Move only type");

 protected:
    explicit GPIOBase(Pin) noexcept;

    GPIOBase(GPIOBase&&) noexcept = default;
    GPIOBase& operator=(GPIOBase&&) noexcept = default;
    // Compiler generated: keeps trivial destructability if we don't define it
    // ouselves ~GPIOBase() noexcept = default;;

 protected:
    std::optional<Pin> pin;
};

static_assert(!std::is_trivially_constructible_v<GPIOBase>);
static_assert(std::is_trivially_destructible_v<GPIOBase>);
static_assert(!std::is_trivially_constructible_v<GPIOBase>);
static_assert(std::is_trivially_destructible_v<GPIOBase>);
}  // namespace detail

enum struct Direction : bool {
    Out = true,
    In = false,
};

template <Direction dir>
struct GPIO final : public pico::detail::GPIOBase {
    static_assert(false, "Use of unspecialized type");
};

template <>
struct GPIO<Direction::Out> final : public pico::detail::GPIOBase {
    explicit GPIO(Pin) noexcept;
    explicit GPIO() noexcept = delete ("You must construct with a known Pin");
    void Pull(PullDir) const noexcept;
};

template <>
struct GPIO<Direction::In> final : public pico::detail::GPIOBase {
    explicit GPIO(Pin) noexcept;
    explicit GPIO() noexcept = delete ("You must construct with a known Pin");
    std::optional<PullDir> Get() const noexcept;
};

static_assert(!std::is_trivially_constructible_v<GPIO<Direction::In>>);
static_assert(std::is_trivially_destructible_v<GPIO<Direction::In>>);
static_assert(!std::is_trivially_constructible_v<GPIO<Direction::Out>>);
static_assert(std::is_trivially_destructible_v<GPIO<Direction::Out>>);
}  // namespace pico

#endif  // SRC_PICO_INCLUDE_GPIO_HPP_
