#pragma once
#include "command.h"
#include "helpers.h"
#include "state.h"
#include <cstdint>
#include <string_view>
#include <tuple>

enum class Direction
{
  Horizontal,
  Vertical
};

struct BaseElementConfig
{
  Vec2 size {};
  Vec2 padding {};
  Color color {};
  Stack<float> child_layout {};
};

template <typename... Elements> struct Element
{
  BaseElementConfig config {};
  std::tuple<Elements...> children {};

  constexpr Element(BaseElementConfig config, Elements... children)
      : config {config}, children {children...}
  {
  }
};

template <typename... Elements> struct Button : Element<Elements...>
{
  std::string_view text {};

  constexpr Button(BaseElementConfig config, Elements... children)
      : Element<Elements...> {config, children...}
  {
  }
};

struct BoxConfig : BaseElementConfig
{
  Direction direction {Direction::Horizontal};
  int gap {};
};

template <typename... Elements> struct Box : Element<Elements...>
{
  BoxConfig config {};

  constexpr Box(BoxConfig config, Elements... children)
      : Element<Elements...> {config, children...}, config {config}
  {
  }
};

// Computes max size of a UI element based on parent size or specified
// layout
constexpr auto compute_max_size(const Vec2 &desired_size, State &state)
{
  if (state.parent.empty()) return desired_size;

  const auto &parent = *state.parent.top().value();
  const auto &own = *state.own.top().value();

  if (parent.child_layout.empty()) {
    return (parent.size - parent.padding * 2) / parent.child_count;
  }

  return Vec2 {
      desired_size.x *
          parent.child_layout.items[own.index % parent.child_count],
      desired_size.y};
}

template <typename... T>
constexpr auto traverse(const std::tuple<T...> &children, State &state)
{
  std::apply(
      [&](const auto &...child) { (process_element(child, state), ...); },
      children);
}

template <typename T, typename... U>
constexpr auto process_element(const T &element, State &state)
{
  auto &own = *state.own.top().value();
  const auto max_size = compute_max_size(element.config.size, state);

  // to separate function
  if constexpr (is_same_template_v<T, Box<U...>>) {
    state.commands.push(BoxData {own.offset, max_size, element.config.color});
  } else if constexpr (is_same_template_v<T, Button<U...>>) {
    state.commands.push(
        ButtonData {own.offset, max_size, element.config.color});
  }

  const auto child_count = std::tuple_size_v<decltype(element.children)>;

  state.parent.push(
      Parent {
          max_size,
          element.config.padding,
          element.config.child_layout,
          child_count,
      });
  state.own.push(Own {own.offset + element.config.padding, 0});
  traverse(element.children, state);
  state.parent.pop();
  state.own.pop();

  own.offset += max_size;
  own.index++;
}

constexpr auto init(const auto &root)
{
  State state {};

  state.own.push(Own {});
  process_element(root, state);
  state.own.pop();

  return state.commands;
}
