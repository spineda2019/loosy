// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// Writer.hpp - Type erased io sink
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef LIBSEB_INCLUDE_SEB_IO_IWRITER_HPP_
#define LIBSEB_INCLUDE_SEB_IO_IWRITER_HPP_

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <new>
#include <span>
#include <type_traits>
//
#include <seb/types.hpp>

namespace pico::io {
template <bool AutoFlush>
class IWriter final {
 public:
    struct VTable final {
        pico::FuncPtr<void, void*, std::span<const std::uint8_t>> write;
    };

 public:
    inline constexpr explicit IWriter(void* impl, VTable const& vt) noexcept
        : buf_{}, sentinel_{0}, impl_{impl}, vt_{&vt} {}

    /// Flushes all buffered data into the underlying implementation
    inline constexpr void Flush() {
        vt_->write(impl_, std::span{buf_.begin(), sentinel_});
        sentinel_ = 0;
    }

    inline constexpr void Add(std::span<const std::uint8_t> mem) {
        using Span = decltype(mem);
        Span::iterator it{mem.begin()};
        while (it != mem.end()) {
            if (sentinel_ == buf_.size()) {
                this->Flush();
            }
            const Buffer::size_type free_space{buf_.size() - sentinel_};
            const Buffer::size_type remaining_to_copy{
                static_cast<Buffer::size_type>(mem.end() - it)};
            const Buffer::size_type to_copy{
                std::min(free_space, remaining_to_copy)};
            Span::iterator const next{it +
                                      static_cast<std::ptrdiff_t>(to_copy)};
            std::copy(it, next, buf_.begin() + sentinel_);
            sentinel_ += to_copy;
            it = next;
        }
    }

    // rule of 5
 public:
    ~IWriter()
        requires(AutoFlush)
    {
        try {
            this->Flush();
        } catch (...) {
        }
    }

 private:
    static inline constexpr auto cache_line{
        std::hardware_constructive_interference_size};
    using Buffer = std::array<std::uint8_t, cache_line>;

 private:
    alignas(cache_line) Buffer buf_;
    Buffer::size_type sentinel_;
    /// May be null if the implementation does not hold internal state
    void* impl_;
    /// May never be null.
    VTable const* vt_;
};

static_assert(std::is_trivially_destructible_v<IWriter<false>>);
static_assert(std::is_trivially_copy_constructible_v<IWriter<false>>);
static_assert(std::is_trivially_copy_assignable_v<IWriter<false>>);
static_assert(std::is_trivially_move_constructible_v<IWriter<false>>);
static_assert(std::is_trivially_move_assignable_v<IWriter<false>>);

static_assert(!std::is_trivially_destructible_v<IWriter<true>>);
}  // namespace pico::io

#endif  // LIBSEB_INCLUDE_SEB_IO_IWRITER_HPP_
