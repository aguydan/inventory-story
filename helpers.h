#pragma once
#include <array>
#include <cstdint>
#include <optional>
#include <type_traits>

constexpr auto STACK_CAPACITY {100};

/* template <template <typename...> class T> struct CommandType
{};

template <> struct CommandType<Box>
{
  using type = BoxCommand;
}; */

/* template <typename T> struct is_std_array : std::false_type
{};

template <typename T, std::size_t N>
struct is_std_array<std::array<T, N>> : std::true_type
{};

template <typename T> constexpr bool is_std_array_v = is_std_array<T>::value; */

template <typename T, typename U> struct is_same_template : std::is_same<T, U>
{};

template <template <typename...> class T, typename... T1, typename... T2>
struct is_same_template<T<T1...>, T<T2...>> : std::true_type
{};

template <typename T, typename U>
constexpr bool is_same_template_v = is_same_template<T, U>::value;

struct Color
{
  std::uint8_t r {};
  std::uint8_t g {};
  std::uint8_t b {};
  std::uint8_t a {};

  constexpr Color(std::uint32_t color = 0) noexcept
  {
    r = {static_cast<std::uint8_t>((color >> 24) & 0xff)};
    g = {static_cast<std::uint8_t>((color >> 16) & 0xff)};
    b = {static_cast<std::uint8_t>((color >> 8) & 0xff)};
    a = {static_cast<std::uint8_t>(color & 0xff)};
  }
};

struct Vec2
{
  float x, y {};

  constexpr Vec2 &operator+=(const Vec2 &other)
  {
    x += other.x;
    y += other.y;
    return *this;
  }

  constexpr Vec2 &operator-=(const Vec2 &other)
  {
    x -= other.x;
    y -= other.y;
    return *this;
  }

  constexpr Vec2 operator+(const Vec2 &other) const
  {
    return Vec2 {x + other.x, y + other.y};
  }

  constexpr Vec2 operator-(const Vec2 &other) const
  {
    return Vec2 {x - other.x, y - other.y};
  }

  constexpr Vec2 operator*(auto other) const
  {
    return Vec2 {x * other, y * other};
  }

  constexpr Vec2 operator/(const Vec2 &other) const
  {
    return Vec2 {x / other.x, y / other.y};
  }

  constexpr Vec2 operator/(auto other) const
  {
    return Vec2 {x / other, y / other};
  }
};

template <typename T> struct Stack
{
  std::array<T, STACK_CAPACITY> items {};
  std::size_t index {};

  constexpr auto push(const T &item)
  {
    items[index] = item;
    index++;
  }

  constexpr std::optional<T *> top()
  {
    if (empty()) return std::nullopt;

    return &items[index - 1];
  }

  constexpr std::optional<T> pop()
  {
    if (empty()) return std::nullopt;

    auto item = std::move(items[index]);
    index--;

    return item;
  }

  constexpr bool empty() const
  {
    if (index < 1) return true;

    return false;
  }
};
