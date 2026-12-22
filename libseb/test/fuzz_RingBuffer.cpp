// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// fuzz_RingBuffer.cpp - Fuzz tests for the RingBuffer type
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <cstddef>
#include <cstdint>
#include <cstdlib>
//
#include <seb/io/RingBuffer.hpp>

// libFuzzer supplies each generated or mutated input as data[0..size).
// `LLVMFuzzerTestOneInput` is a special function that the fuzzer will know
// to call with our fuzzed inputs
extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data,
                                      std::size_t size) {
    constexpr std::size_t kSlots = 8;
    constexpr std::size_t kCapacity = kSlots - 1;
    pico::io::RingBuffer<std::uint8_t, kSlots> buffer;

    for (std::size_t i = 0; i < size; ++i) {
        const auto value = data[i];
        const auto result = (value & 1U) != 0
                                ? buffer.Emplace(value)
                                : buffer.Push(static_cast<std::uint8_t>(value));

        if (result.has_value() != (i < kCapacity)) {
            std::abort();
        }
    }

    return 0;
}
