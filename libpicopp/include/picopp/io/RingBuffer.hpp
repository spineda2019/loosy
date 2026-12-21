// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// RingBuffer.hpp - thread safe ring buffer impl
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef LIBPICOPP_INCLUDE_PICOPP_IO_RINGBUFFER_HPP_
#define LIBPICOPP_INCLUDE_PICOPP_IO_RINGBUFFER_HPP_

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

namespace pico::io {
/// Wait-free thread safe ring buffer. Shamelessly ripped from Erik Rigtorp's
/// blog
///
/// The blog: https://rigtorp.se/ringbuffer/
template <class T, std::size_t N>
    requires(std::is_copy_constructible_v<T> && N >= 2)
class RingBuffer final {
 public:
    enum struct Err : std::uint8_t {
        Mem,
    };

 public:
    inline constexpr explicit RingBuffer() noexcept
        : buf_{}, read_idx_{0}, write_idx_{0} {}

    [[nodiscard]]
    inline constexpr std::expected<void, Err> Push(T&& val) noexcept {
        const auto write_idx = write_idx_.load(std::memory_order_relaxed);
        auto next = write_idx + 1;
        if (next == buf_.size()) {
            next = 0;
        }
        if (next == read_idx_.load(std::memory_order_acquire)) {
            return std::unexpected(Err::Mem);
        }

        if constexpr (!std::is_trivially_destructible_v<T>) {
            std::destroy_at(buf_.begin() + write_idx);
        }
        std::construct_at(buf_.begin() + write_idx, std::forward<T&&>(val));
        write_idx_.store(next, std::memory_order_release);
        return std::expected<void, Err>{};
    }

    template <class... Args>
        requires std::is_constructible_v<T, Args&&...>
    [[nodiscard]]
    inline constexpr std::expected<void, Err> Emplace(Args&&... val) noexcept {
        const auto write_idx = write_idx_.load(std::memory_order_relaxed);
        auto next = write_idx + 1;
        if (next == buf_.size()) {
            next = 0;
        }
        if (next == read_idx_.load(std::memory_order_acquire)) {
            return std::unexpected(Err::Mem);
        }

        if constexpr (!std::is_trivially_destructible_v<T>) {
            std::destroy_at(buf_.begin() + write_idx);
        }
        std::construct_at(buf_.begin() + write_idx, std::forward<Args>(val)...);
        write_idx_.store(next, std::memory_order_release);
        return std::expected<void, Err>{};
    }

 private:
    static inline constexpr auto cache_line{
        // std::hardware_destructive_interference_size
        // ^ I want to use that, but this gives us compiler errors
        64};
    std::array<T, N> buf_;
    alignas(cache_line) std::atomic<std::size_t> read_idx_;
    alignas(cache_line) std::atomic<std::size_t> write_idx_;
};
}  // namespace pico::io

#endif  // LIBPICOPP_INCLUDE_PICOPP_IO_RINGBUFFER_HPP_
