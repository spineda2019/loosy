// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// RingBuffer.hpp - thread safe ring buffer impl
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef LIBSEB_INCLUDE_SEB_IO_RINGBUFFER_HPP_
#define LIBSEB_INCLUDE_SEB_IO_RINGBUFFER_HPP_

#include <algorithm>
#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <memory>
#include <type_traits>
#include <utility>

namespace seb::io {
/// Wait-free thread safe ring buffer. Shamelessly ripped from Erik Rigtorp's
/// blog
///
/// The blog: https://rigtorp.se/ringbuffer/
template <class T, std::size_t N>
    requires(std::is_default_constructible_v<T> && N >= 2)
class RingBuffer final {
 public:
    using value_type = T;
    static inline constexpr std::size_t capacity{N};

    enum struct Err : std::uint8_t {
        Mem,
        CouldNotRemove,
    };

    /// Tag type for Overloading `Pop`
    struct PopNoReturn final {};

 public:
    inline constexpr explicit RingBuffer() noexcept(
        std::is_nothrow_default_constructible_v<T>)
        : buf_{}, read_idx_{0}, write_idx_{0} {}

    /// CAUTION!: While `RingBuffer` is movable, it is not atomic
    inline constexpr explicit RingBuffer(RingBuffer&& other) noexcept(
        std::is_nothrow_move_constructible_v<T>)
        : buf_{std::move(other.buf_)},
          read_idx_{other.read_idx_.load()},  // just copy in the underlying val
          write_idx_{other.write_idx_.load()} {}
    /// CAUTION!: While `RingBuffer` is movable, it is not atomic
    inline constexpr RingBuffer& operator=(RingBuffer&& other) noexcept(
        std::is_nothrow_move_constructible_v<T>) {
        if (this != &other) {
            buf_ = std::move(other.buf_);
            // just copy in the underlying vals
            read_idx_ = other.read_idx_.load();
            write_idx_ = other.write_idx_.load();
        }

        return *this;
    }
    inline constexpr explicit RingBuffer(RingBuffer const& other) =
        delete ("Atomics are not copyable");
    inline constexpr RingBuffer& operator=(RingBuffer const& other) =
        delete ("Atomics are not copyable");

    [[nodiscard]]
    inline constexpr std::expected<void, Err> Push(T&& val) noexcept
        requires(std::is_nothrow_constructible_v<T, T &&>)
    {
        const auto write_idx = write_idx_.load(std::memory_order_relaxed);
        auto next = write_idx + 1;
        if (next == capacity) {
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
        requires std::is_nothrow_constructible_v<T, Args&&...>
    [[nodiscard]]
    inline constexpr std::expected<void, Err> Emplace(Args&&... val) noexcept {
        const auto write_idx = write_idx_.load(std::memory_order_relaxed);
        auto next = write_idx + 1;
        if (next == capacity) {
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

    /// Pops a value from the buffer if possible and returns it by value. The
    /// object in the values original memory location will in a moved-from state
    inline constexpr std::expected<T, Err> Pop() noexcept
        requires(std::is_nothrow_move_constructible_v<T>)
    {
        auto const read_idx{read_idx_.load(std::memory_order_relaxed)};
        if (read_idx == write_idx_.load(std::memory_order_acquire)) {
            return std::unexpected(Err::CouldNotRemove);
        }

        // should leave what is in  buf_[read_idx] in a valid but unspecified
        // (moved-from) state
        T val{std::move(buf_[read_idx])};

        auto next_read_idx{read_idx + 1};
        if (next_read_idx == capacity) {
            next_read_idx = 0;
        }
        read_idx_.store(next_read_idx, std::memory_order_release);

        return val;
    }

    /// like `Pop` with no input arguments, but the popped object will be
    /// destructed in place (unless it is trivially destructible) instead of
    /// returning the popped value
    inline constexpr std::expected<void, Err> Pop(PopNoReturn) noexcept {
        auto const read_idx{read_idx_.load(std::memory_order_relaxed)};
        if (read_idx == write_idx_.load(std::memory_order_acquire)) {
            return std::unexpected(Err::CouldNotRemove);
        }

        if constexpr (!std::is_trivially_destructible_v<T>) {
            std::destroy_at(buf_.begin() + read_idx);
        }
        std::construct_at(buf_.begin() + read_idx);

        auto next_read_idx{read_idx + 1};
        if (next_read_idx == capacity) {
            next_read_idx = 0;
        }
        read_idx_.store(next_read_idx, std::memory_order_release);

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
}  // namespace seb::io

#endif  // LIBSEB_INCLUDE_SEB_IO_RINGBUFFER_HPP_
