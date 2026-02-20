#pragma once
#include "command.h"
#include "helpers.h"
#include "state.h"
#include <algorithm>
#include <cstdint>
#include <string_view>
#include <tuple>

struct BaseElementConfig
{
  Vec2 size {};
  Vec2 padding {};
  Color color {};
  Stack<float> child_layout {};
};

struct BoxConfig : BaseElementConfig
{
  Direction direction {Direction::Vertical};
  int gap {};
};

struct ButtonConfig : BaseElementConfig
{
  std::string_view text {};
};

template <typename... T> struct BaseElement
{
  BaseElementConfig config {};
  std::tuple<T...> children {};

  constexpr BaseElement(BaseElementConfig config, T... children)
      : config {std::move(config)}, children {std::move(children)...}
  {
  }
};

template <typename... T> struct Button
{
  BaseElement<T...> base {};
  ButtonConfig config {};

  constexpr Button(ButtonConfig config, T... children)
      : base {config, children...}, config {config}
  {
  }

  constexpr const auto &children() const noexcept { return base.children; }
};

template <typename... T> struct Box
{
  BaseElement<T...> base {};
  BoxConfig config {};

  constexpr Box(BoxConfig config, T... children)
      : base {config, children...}, config {config}
  {
  }

  constexpr const auto &children() const noexcept { return base.children; }
};

// Computes size of a current UI element based on parent size or specified
// layout
constexpr auto compute_size(const Vec2 &desired_size, State &state)
{
  if (state.parent.empty()) return desired_size;
  const auto &parent = *state.parent.top();

  // the space inside the parent without padding
  const auto bounding_box = (parent.size - parent.padding * 2);

  if (parent.child_layout.empty()) {
    if (parent.direction == Direction::Vertical) {
      return Vec2 {std::min(desired_size.x, bounding_box.x), desired_size.y};
    } else {
      return Vec2 {desired_size.x, std::min(desired_size.y, bounding_box.y)};
    }
  };

  const auto &own = *state.own.top();

  if (parent.direction == Direction::Vertical) {
    return Vec2 {
        desired_size.x,
        bounding_box.y *
            parent.child_layout.items[own.index % parent.child_layout.size()]};
  } else {
    return Vec2 {
        bounding_box.x *
            parent.child_layout.items[own.index % parent.child_layout.size()],
        desired_size.y};
  }
}

// Computes offset of a next UI element inside parent
constexpr auto compute_next_offset(const Vec2 &prev_size, State &state)
{
  // maybe theres a way to check parent and own once in the process function
  if (state.parent.empty()) return Vec2 {};

  auto &parent = *state.parent.top();
  auto &own = *state.own.top();

  if (parent.child_layout.empty()) {
    if (parent.direction == Direction::Vertical) {
      return own.offset + Vec2 {0, prev_size.y};
    } else {
      return own.offset + Vec2 {prev_size.x, 0};
    }
  }

  const auto next_row_index = (own.index + 1) % parent.child_layout.size();
  float x_offset {};
  float y_offset {};

  // to a separate function that changes depending on passing y or x by
  // reference
  if (parent.direction == Direction::Vertical) {
    if (next_row_index == 0) {
      x_offset = own.offset.x + own.max_sibling_size.x;
      y_offset = parent.offset.y;
      own.max_sibling_size = Vec2 {};
    } else {
      x_offset = own.offset.x;
      y_offset = own.offset.y + prev_size.y;
    }
  } else {
    if (next_row_index == 0) {
      x_offset = parent.offset.x;
      y_offset = own.offset.y + own.max_sibling_size.y;
      own.max_sibling_size = Vec2 {};
    } else {
      x_offset = own.offset.x + prev_size.x;
      y_offset = own.offset.y;
    }
  }

  return Vec2 {x_offset, y_offset};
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
  auto &own = *state.own.top();
  const auto size = compute_size(element.config.size, state);

  own.max_sibling_size = Vec2 {
      std::max(own.max_sibling_size.x, size.x),
      std::max(own.max_sibling_size.y, size.y)};

  // to separate function
  if constexpr (is_same_template_v<T, Box<U...>>) {
    state.commands.push(BoxData {own.offset, size, element.config.color});
  } else if constexpr (is_same_template_v<T, Button<U...>>) {
    state.commands.push(ButtonData {own.offset, size, element.config.color});
  }

  state.parent.push(
      Parent {
          own.offset + element.config.padding,
          size,
          element.config.padding,
          element.config.direction,
          element.config.child_layout,
      });
  state.own.push(Own {own.offset + element.config.padding});
  traverse(element.children(), state);
  state.parent.pop();
  state.own.pop();

  own.offset = compute_next_offset(size, state);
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
