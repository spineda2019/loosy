// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// test_RingBuffer.cpp - Unit tests for the RingBuffer type
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <gtest/gtest.h>
//
#include <cstdint>
//
#include <seb/io/RingBuffer.hpp>

#define test_suite_name RingBufferTests

TEST(test_suite_name, simple_pushes_and_pops) {
    seb::io::RingBuffer<std::uint8_t, 8> char_ring_buf{};
    {
        const auto result{char_ring_buf.Push(42)};
        ASSERT_TRUE(result.has_value());
    }

    {
        const auto pop_result{char_ring_buf.Pop()};
        ASSERT_TRUE(pop_result.has_value());
        ASSERT_EQ(pop_result.value(), 42);
    }

    {
        const auto pop_result{char_ring_buf.Pop()};
        ASSERT_FALSE(pop_result.has_value());
    }
}
