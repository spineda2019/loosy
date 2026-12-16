// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// Writer.hpp - Type erased io sink
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef LIBPICOPP_INCLUDE_PICOPP_IO_WRITER_HPP_
#define LIBPICOPP_INCLUDE_PICOPP_IO_WRITER_HPP_

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <new>
#include <span>
#include <type_traits>
//
#include <picopp/types.hpp>

namespace pico::io {
class IWriter final {
 public:
    struct VTable final {
        pico::FuncPtr<void, void*, std::span<const std::uint8_t>> write;
    };

 public:
    inline constexpr explicit IWriter(void* impl, VTable const& vt) noexcept
        : buf_{}, sentinel_{buf_.begin()}, impl_{impl}, vt_{&vt} {}

    /// Flushes all buffered data into the underlying implementation
    inline constexpr void Flush() {
        vt_->write(impl_, std::span{buf_.begin(), sentinel_});
        sentinel_ = buf_.begin();
    }

    inline constexpr void Add(std::span<const std::uint8_t> mem) {
        using Span = decltype(mem);
        Span::iterator it{mem.begin()};
        while (it != mem.end()) {
            if (sentinel_ == buf_.end()) {
                this->Flush();
            }
            const std::ptrdiff_t free_space{buf_.end() - sentinel_};
            const std::ptrdiff_t remaining_to_copy{mem.end() - it};
            const std::ptrdiff_t to_copy{
                std::min(free_space, remaining_to_copy)};
            Span::iterator const next{it + to_copy};
            sentinel_ = std::copy(it, next, sentinel_);
            it = next;
        }
    }

 private:
    static inline constexpr auto cache_line{
        std::hardware_constructive_interference_size};
    using Buffer = std::array<std::uint8_t, cache_line>;

 private:
    alignas(cache_line) Buffer buf_;
    Buffer::iterator sentinel_;
    void* impl_;
    VTable const* vt_;
};

static_assert(std::is_trivially_destructible_v<IWriter>);
}  // namespace pico::io

#endif  // LIBPICOPP_INCLUDE_PICOPP_IO_WRITER_HPP_
