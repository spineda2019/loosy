// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// types.hpp - Common type definitions
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef LIBPICOPP_INCLUDE_PICOPP_TYPES_HPP_
#define LIBPICOPP_INCLUDE_PICOPP_TYPES_HPP_

namespace pico {
template <class Ret, class... Args>
using FuncPtr = Ret (*)(Args...);
}

#endif  // LIBPICOPP_INCLUDE_PICOPP_TYPES_HPP_
