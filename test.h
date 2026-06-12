#include "helpers.h"
#include "state.h"
#include <algorithm>
#include <functional>
#include <string_view>
#include <tuple>
#include <type_traits>

namespace tory
{
  struct BaseConfig
  {
    Vec2 size {};
    Vec2 padding {};
    Color color {};
  };

  struct BaseElement
  {
    constexpr explicit BaseElement(BaseConfig config) : config_ {config} {}

    constexpr const auto &size() const noexcept { return config_.size; }
    constexpr const auto &padding() const noexcept { return config_.padding; }
    constexpr const auto &color() const noexcept { return config_.color; }

  private:
    BaseConfig config_ {};
  };

  struct Button : BaseElement
  {
    constexpr explicit Button(BaseConfig config, std::string_view text)
        : BaseElement {config}, text_ {text}
    {}

    std::string_view text_ {};
  };

  // only box elements have [children]
  template <typename... E> struct Box : BaseElement
  {
    constexpr explicit Box(
        BaseConfig config,
        Direction direction,
        Stack<float> child_layout,
        int gap,
        E... children)
        : BaseElement {config}, direction_ {direction},
          child_layout_ {child_layout}, gap_ {gap},
          children_ {std::make_tuple(children...)}
    {}

    constexpr explicit Box(
        BaseConfig config,
        Direction direction,
        E... children)
        : BaseElement {config}, direction_ {direction},
          children_ {std::make_tuple(children...)}
    {}

    constexpr const auto &children() const noexcept { return children_; }

    Direction direction_ {};
    Stack<float> child_layout_ {};
    int gap_ {};
    std::tuple<E...> children_ {};
  };

  template <typename... E> struct HBox : Box<E...>
  {
    constexpr explicit HBox(
        BaseConfig config,
        Stack<float> child_layout,
        int gap,
        E... children)
        : Box<E...> {
              config,
              Direction::Horizontal,
              child_layout,
              gap,
              children...}
    {}

    constexpr explicit HBox(BaseConfig config, E... children)
        : Box<E...> {config, Direction::Horizontal, children...}
    {}
  };

  template <typename... E> struct VBox : Box<E...>
  {
    constexpr explicit VBox(
        BaseConfig config,
        Stack<float> child_layout,
        int gap,
        E... children)
        : Box<E...> {
              config,
              Direction::Vertical,
              child_layout,
              gap,
              children...}
    {}

    constexpr explicit VBox(BaseConfig config, E... children)
        : Box<E...> {config, Direction::Vertical, children...}
    {}
  };

  constexpr auto compute_next_offset(
      const Vec2 &prev_size,
      Parent &parent,
      Own &own)
  {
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

    // to a separate function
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

  constexpr auto compute_size(
      const Vec2 &desired_size,
      Parent &parent,
      Own &own)
  {
    // the space inside the parent without padding
    const auto bounding_box = (parent.size - parent.padding * 2);

    if (parent.child_layout.empty()) {
      if (parent.direction == Direction::Vertical) {
        return Vec2 {std::min(desired_size.x, bounding_box.x), desired_size.y};
      } else {
        return Vec2 {desired_size.x, std::min(desired_size.y, bounding_box.y)};
      }
    };

    if (parent.direction == Direction::Vertical) {
      return Vec2 {
          desired_size.x,
          bounding_box.y * parent.child_layout
                               .items[own.index % parent.child_layout.size()]};
    } else {
      return Vec2 {
          bounding_box.x *
              parent.child_layout.items[own.index % parent.child_layout.size()],
          desired_size.y};
    }
  }

  constexpr auto process_element(std::string_view element, State &state)
  {
    state.contexts.insert(element, *state.parent.top());
  }

  // forward declaration
  template <typename... T>
  constexpr auto traverse(const std::tuple<T...> &children, State &state);

  template <typename T>
    requires std::is_base_of_v<BaseElement, T>
  constexpr auto process_element(const T &element, State &state)
  {
    auto &own = *state.own.top();
    const auto size = state.parent.empty()
                          ? element.size()
                          : compute_size(
                                element.size(), *state.parent.top(), own);

    own.max_sibling_size = Vec2 {
        std::max(own.max_sibling_size.x, size.x),
        std::max(own.max_sibling_size.y, size.y)};

    state.render_data.push(BoxData {own.offset, size, element.color()});

    if constexpr (requires { element.children(); }) {
      state.parent.push(
          Parent {
              own.offset + element.padding(),
              size,
              element.padding(),
              element.direction_,
              element.child_layout_,
          });
      // rename own to self???
      state.own.push(Own {own.offset + element.padding()});
      traverse(element.children(), state);
      state.parent.pop();
      state.own.pop();
    }

    own.offset = state.parent.empty()
                     ? Vec2 {}
                     : compute_next_offset(size, *state.parent.top(), own);
    own.index++;
  }

  template <typename... T>
  constexpr auto traverse(const std::tuple<T...> &children, State &state)
  {
    std::apply(
        [&state](const auto &...child) {
          (process_element(child, state), ...);
        },
        children);
  }

  constexpr auto init(const auto &root)
  {
    State state {};

    state.own.push(Own {});
    process_element(root, state);
    state.own.pop();

    return state.render_data;
  }
} // namespace tory
