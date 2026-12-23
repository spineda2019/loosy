// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// test_IWriter.cpp - Unit tests for the IWriter interface
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <gtest/gtest.h>
//
#include <string>
//
#include <cstdint>
#include <seb/io/IWriter.hpp>

#define test_suite_name IWriterTests

TEST(test_suite_name, AutoFlush) {
    struct WriterImpl final {
        std::string written{};

        constexpr void Write(std::span<const std::uint8_t> bytes) {
            written.append_range(bytes);
        }
    };

    // runtime
    {
        WriterImpl concrete_impl{};
        const seb::io::IWriter<true>::VTable vtab{
            .write =
                [](void* opaque_self, std::span<const std::uint8_t> bytes) {
                    static_cast<WriterImpl*>(opaque_self)->Write(bytes);
                },
        };

        {
            seb::io::IWriter<true> writer{&concrete_impl, vtab};
            ASSERT_TRUE(concrete_impl.written.empty());
            const std::array<std::uint8_t, 2> to_add{'a', 'b'};
            writer.Add(to_add);
            ASSERT_TRUE(concrete_impl.written.empty());
        }

        ASSERT_TRUE(!concrete_impl.written.empty());
        ASSERT_EQ(concrete_impl.written.compare("ab"), 0);
    }

    // comptime
    {
        constexpr auto func = []() -> bool {
            WriterImpl concrete_impl{};
            const seb::io::IWriter<true>::VTable vtab{
                .write =
                    [](void* opaque_self, std::span<const std::uint8_t> bytes) {
                        static_cast<WriterImpl*>(opaque_self)->Write(bytes);
                    },
            };

            {
                seb::io::IWriter<true> writer{&concrete_impl, vtab};
                if (!concrete_impl.written.empty()) {
                    return false;
                }
                const std::array<std::uint8_t, 2> to_add{'a', 'b'};
                writer.Add(to_add);
                if (!concrete_impl.written.empty()) {
                    return false;
                }
            }

            return concrete_impl.written.compare("ab") == 0;
        };

        // this is proof that the whole type, even our manual vtable machinery,
        // is constexpr compatable so long as the implementing type the vtable
        // points to is as well. Thanks for the inspo zig!
        static_assert(func());
    }
}

TEST(test_suite_name, NoFlush) {
    struct WriterImpl final {
        std::string written{};

        constexpr void Write(std::span<const std::uint8_t> bytes) {
            written.append_range(bytes);
        }
    };

    // runtime
    {
        WriterImpl concrete_impl{};
        const seb::io::IWriter<false>::VTable vtab{
            .write =
                [](void* opaque_self, std::span<const std::uint8_t> bytes) {
                    static_cast<WriterImpl*>(opaque_self)->Write(bytes);
                },
        };

        {
            seb::io::IWriter<false> writer{&concrete_impl, vtab};
            ASSERT_TRUE(concrete_impl.written.empty());
            const std::array<std::uint8_t, 2> to_add{'a', 'b'};
            writer.Add(to_add);
            ASSERT_TRUE(concrete_impl.written.empty());
        }

        ASSERT_TRUE(concrete_impl.written.empty());
        ASSERT_NE(concrete_impl.written.compare("ab"), 0);
    }
}
