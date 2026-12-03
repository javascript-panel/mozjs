/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

/* Provides checked integers operations, detecting overflow. */

#ifndef mozilla_CheckedArithmetic_h
#define mozilla_CheckedArithmetic_h

namespace mozilla {

template <typename T>
[[nodiscard]] constexpr bool SafeAdd(T lhs, T rhs, T* res) {
#if defined(_MSC_VER) && !defined(__clang__)
  if constexpr (std::is_unsigned_v<T>) {
    *res = lhs + rhs;
    return *res >= lhs;
  } else {
    if ((rhs > 0 && lhs > std::numeric_limits<T>::max() - rhs) ||
        (rhs < 0 && lhs < std::numeric_limits<T>::min() - rhs)) {
      return false;
    }
    *res = lhs + rhs;
    return true;
  }
#else
  return !__builtin_add_overflow(lhs, rhs, res);
#endif
}

template <typename T>
[[nodiscard]] constexpr bool SafeSub(T lhs, T rhs, T* res) {
#if defined(_MSC_VER) && !defined(__clang__)
  if constexpr (std::is_unsigned_v<T>) {
    if (lhs < rhs) {
      return false;
    }
    *res = lhs - rhs;
    return true;
  } else {
    if ((rhs > 0 && lhs < std::numeric_limits<T>::min() + rhs) ||
        (rhs < 0 && lhs > std::numeric_limits<T>::max() + rhs)) {
      return false;
    }
    *res = lhs - rhs;
    return true;
  }
#else
  return !__builtin_sub_overflow(lhs, rhs, res);
#endif
}

template <typename T>
[[nodiscard]] constexpr bool SafeMul(T lhs, T rhs, T* res) {
#if defined(_MSC_VER) && !defined(__clang__)
  if constexpr (std::is_unsigned_v<T>) {
    if (rhs != 0 && lhs > std::numeric_limits<T>::max() / rhs) {
      return false;
    }
  } else {
    const T max = std::numeric_limits<T>::max();
    const T min = std::numeric_limits<T>::min();

    if (lhs != 0 && rhs != 0) {
      if (lhs > 0) {
        if (rhs > 0) {
          if (lhs > max / rhs) return false;
        } else {
          if (rhs < min / lhs) return false;
        }
      } else {
        if (rhs > 0) {
          if (lhs < min / rhs) return false;
        } else {
          if (lhs != 0 && rhs < max / lhs) return false;
        }
      }
    }
  }

  *res = lhs * rhs;
  return true;
#else
  return !__builtin_mul_overflow(lhs, rhs, res);
#endif
}

}  // namespace mozilla

#endif /* mozilla_CheckedArithmetic_h */
