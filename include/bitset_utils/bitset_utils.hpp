#pragma once

#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <vector>

namespace bitset_utils
{
  /**
   * @brief Returns true if the bit at position `pos` is set.
   */
  template <typename T>
  constexpr bool test(T value, std::size_t pos) noexcept
  {
    static_assert(std::is_integral_v<T>, "T must be integral");
    return (value >> pos) & T{1};
  }

  /**
   * @brief Sets the bit at position `pos`.
   */
  template <typename T>
  constexpr T set(T value, std::size_t pos) noexcept
  {
    static_assert(std::is_integral_v<T>, "T must be integral");
    return value | (T{1} << pos);
  }

  /**
   * @brief Clears the bit at position `pos`.
   */
  template <typename T>
  constexpr T clear(T value, std::size_t pos) noexcept
  {
    static_assert(std::is_integral_v<T>, "T must be integral");
    return value & ~(T{1} << pos);
  }

  /**
   * @brief Toggles the bit at position `pos`.
   */
  template <typename T>
  constexpr T toggle(T value, std::size_t pos) noexcept
  {
    static_assert(std::is_integral_v<T>, "T must be integral");
    return value ^ (T{1} << pos);
  }

  /**
   * @brief Returns a mask with bit `pos` set.
   */
  template <typename T>
  constexpr T mask(std::size_t pos) noexcept
  {
    static_assert(std::is_integral_v<T>, "T must be integral");
    return T{1} << pos;
  }

  /**
   * @brief Returns a mask covering bits [from, to] inclusive.
   */
  template <typename T>
  constexpr T mask_range(std::size_t from, std::size_t to) noexcept
  {
    static_assert(std::is_integral_v<T>, "T must be integral");
    return ((T{1} << (to - from + 1)) - 1) << from;
  }

  /**
   * @brief Counts the number of set bits.
   */
  template <typename T>
  inline std::size_t popcount(T value) noexcept
  {
    static_assert(std::is_integral_v<T>, "T must be integral");

#if defined(__GNUG__) || defined(__clang__)
    if constexpr (sizeof(T) <= sizeof(unsigned int))
      return __builtin_popcount(static_cast<unsigned int>(value));
    else if constexpr (sizeof(T) <= sizeof(unsigned long))
      return __builtin_popcountl(static_cast<unsigned long>(value));
    else
      return __builtin_popcountll(static_cast<unsigned long long>(value));
#else
    std::size_t count = 0;
    while (value)
    {
      value &= (value - 1);
      ++count;
    }
    return count;
#endif
  }

  /**
   * @brief Returns true if exactly one bit is set.
   */
  template <typename T>
  constexpr bool is_power_of_two(T value) noexcept
  {
    static_assert(std::is_integral_v<T>, "T must be integral");
    return value && !(value & (value - 1));
  }

  /**
   * @brief Returns index of lowest set bit.
   * Undefined if value == 0.
   */
  template <typename T>
  inline std::size_t ctz(T value) noexcept
  {
    static_assert(std::is_integral_v<T>, "T must be integral");

#if defined(__GNUG__) || defined(__clang__)
    if constexpr (sizeof(T) <= sizeof(unsigned int))
      return __builtin_ctz(static_cast<unsigned int>(value));
    else if constexpr (sizeof(T) <= sizeof(unsigned long))
      return __builtin_ctzl(static_cast<unsigned long>(value));
    else
      return __builtin_ctzll(static_cast<unsigned long long>(value));
#else
    std::size_t index = 0;
    while ((value & 1) == 0)
    {
      value >>= 1;
      ++index;
    }
    return index;
#endif
  }

  /**
   * @brief Extract bits in range [from, to].
   */
  template <typename T>
  constexpr T extract(T value, std::size_t from, std::size_t to) noexcept
  {
    static_assert(std::is_integral_v<T>, "T must be integral");
    return (value & mask_range<T>(from, to)) >> from;
  }

  /**
   * @brief Insert `bits` into range [from, to].
   */
  template <typename T>
  constexpr T insert(T value, T bits, std::size_t from, std::size_t to) noexcept
  {
    static_assert(std::is_integral_v<T>, "T must be integral");

    const T m = mask_range<T>(from, to);
    value &= ~m;
    value |= (bits << from) & m;
    return value;
  }

} // namespace bitset_utils
