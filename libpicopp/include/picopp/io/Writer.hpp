// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// Writer.hpp - Type erased io sink
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef LIBPICOPP_INCLUDE_PICOPP_IO_WRITER_HPP_
#define LIBPICOPP_INCLUDE_PICOPP_IO_WRITER_HPP_

#include <array>
#include <cstdint>
#include <iterator>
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
        vt_->write(impl_, std::span{sentinel_, buf_.end()});
    }

    inline constexpr void Add(std::span<const std::uint8_t> mem) {
        if (std::ssize(mem) > buf_.end() - sentinel_) {
            this->Flush();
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
