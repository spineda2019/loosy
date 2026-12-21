// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// main.cpp - Simple blink impl
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef LIBPICOPP_INCLUDE_PICOPP_GPIO_HPP_
#define LIBPICOPP_INCLUDE_PICOPP_GPIO_HPP_

#include <type_traits>
//
#include "Pin.hpp"

namespace pico {

enum struct PullDir : bool {
    High = true,
    Low = false,
};

enum struct Direction : bool {
    Out = true,
    In = false,
};

/// Represents an object that controls a GPIO that is either an input,
/// or output, but never both at the same time.
///
/// An object of this type may not change owners, nor be copied. Such cases
/// shouldn't be needed many times, if at all, in a pi pico setting anyhow.
template <Direction dir>
struct GPIO final {
    void Pull(PullDir) const noexcept
        requires(dir == Direction::Out);
    [[nodiscard]]
    PullDir Get() const noexcept
        requires(dir == Direction::In);

    explicit GPIO(pico::pins::GpioPin) noexcept;

    // Rule of 5-ish
 public:
    GPIO(GPIO const&) = delete ("A GPIO resource may not be shared");
    GPIO(GPIO&&) = delete ("A GPIO's owner may not change during runtime");
    GPIO& operator=(GPIO const&) = delete ("A GPIO resource may not be shared");
    GPIO& operator=(GPIO&&) =
        delete ("A GPIO's owner may not change during runtime");
    // ~GPIO remains compiler-defined to keep trivial destructibility

 private:
    pico::pins::GpioPin pin;

    // statics
 private:
    static inline constexpr Direction dir_{dir};
};

template <>
GPIO<Direction::Out>::GPIO(pins::GpioPin) noexcept;
template <>
GPIO<Direction::In>::GPIO(pins::GpioPin) noexcept;
template <>
void GPIO<Direction::Out>::Pull(PullDir) const noexcept;
template <>
[[nodiscard]]
PullDir GPIO<Direction::In>::Get() const noexcept;

static_assert(!std::is_trivially_constructible_v<GPIO<Direction::In>>);
static_assert(std::is_trivially_destructible_v<GPIO<Direction::In>>);
static_assert(!std::is_trivially_constructible_v<GPIO<Direction::Out>>);
static_assert(std::is_trivially_destructible_v<GPIO<Direction::Out>>);

/// A wrapper around a `GPIO::<Direction::Out>` that provides simple blinking
/// APIs, for things like status LEDs.
class Blinker final {
 public:
    /// Initialize a blinker with a GPIO and a specific pull direction
    explicit Blinker(pico::pins::GpioPin, pico::PullDir) noexcept;

    void Blink() noexcept;

 private:
    GPIO<Direction::Out> gpio;
    pico::PullDir pull_dir;
};
}  // namespace pico

#endif  // LIBPICOPP_INCLUDE_PICOPP_GPIO_HPP_
