#pragma once
#include <array>
#include <cstdint>
#include <optional>
#include <type_traits>

inline constexpr auto STACK_CAPACITY {100};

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
inline constexpr bool is_same_template_v = is_same_template<T, U>::value;

// hashing stuff
inline constexpr std::uint32_t default_basis = 0x811C9DC5;
inline constexpr std::uint32_t prime = 0x01000193;

constexpr std::uint32_t fnv1a(
    const char *text,
    std::uint32_t value = default_basis)
{
  return text[0] == '\0'
             ? value
             : fnv1a(
                   &text[1],
                   (value ^ static_cast<std::uint32_t>(text[0])) * prime);
}

struct Color
{
  std::uint8_t r {}, g {}, b {}, a {};

  constexpr Color() = default;
  constexpr Color(std::uint32_t color)
      : r {static_cast<std::uint8_t>((color >> 24) & 0xff)},
        g {static_cast<std::uint8_t>((color >> 16) & 0xff)},
        b {static_cast<std::uint8_t>((color >> 8) & 0xff)},
        a {static_cast<std::uint8_t>(color & 0xff)}
  {}
};

enum class Direction
{
  Horizontal,
  Vertical
};

struct Vec2
{
  float x {}, y {};

  constexpr Vec2 &operator+=(const Vec2 &other) noexcept
  {
    x += other.x;
    y += other.y;
    return *this;
  }

  constexpr Vec2 &operator-=(const Vec2 &other) noexcept
  {
    x -= other.x;
    y -= other.y;
    return *this;
  }

  constexpr Vec2 operator+(const Vec2 &other) const noexcept
  {
    return Vec2 {x + other.x, y + other.y};
  }

  constexpr Vec2 operator-(const Vec2 &other) const noexcept
  {
    return Vec2 {x - other.x, y - other.y};
  }

  constexpr Vec2 operator*(auto other) const noexcept
  {
    return Vec2 {x * other, y * other};
  }

  constexpr Vec2 operator/(const Vec2 &other) const noexcept
  {
    return Vec2 {x / other.x, y / other.y};
  }

  constexpr Vec2 operator/(auto other) const noexcept
  {
    return Vec2 {x / other, y / other};
  }
};

template <typename T> struct Stack
{
  std::array<T, STACK_CAPACITY> items {};
  std::size_t index {};

  template <typename... U>
    requires(std::is_same_v<U, T> && ...)
  constexpr Stack(U &&...l) noexcept
      : items {std::forward<U>(l)...}, index {sizeof...(U)}
  {}

  constexpr auto push(const T &item)
  {
    items[index] = item;
    index++;
  }

  constexpr auto push(T &&item)
  {
    items[index] = std::move(item);
    index++;
  }

  constexpr T *top()
  {
    if (empty()) return nullptr;

    return &items[index - 1];
  }

  constexpr std::optional<T> pop()
  {
    if (empty()) return std::nullopt;

    index--;
    return std::move(items[index + 1]);
  }

  constexpr bool empty() const noexcept { return (index < 1) ? true : false; }

  constexpr std::size_t size() const noexcept { return index; }
};
