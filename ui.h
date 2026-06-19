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

  // reset max size to 0 if the next child begins on a new row or column
  // (depending on parent's direction and child layout)
  constexpr auto reset_max_size(const ParentContext &parent)
  {
    const auto &child = parent.child;
    if (parent.child_layout.empty()) return child.max_size;

    const auto next_row_index = (child.index + 1) % parent.child_layout.size();
    return next_row_index == 0 ? Vec2 {} : child.max_size;
  }

  constexpr auto compute_next_offset(
      const Vec2 &prev_size,
      const ParentContext &parent)
  {
    const auto &child = parent.child;
    const bool is_vertical = parent.direction == Direction::Vertical;

    if (parent.child_layout.empty()) {
      if (is_vertical) {
        return child.offset + Vec2 {0, prev_size.y};
      } else {
        return child.offset + Vec2 {prev_size.x, 0};
      }
    }

    const auto next_row_index = (child.index + 1) % parent.child_layout.size();
    float x_offset {};
    float y_offset {};

    if (next_row_index == 0) {
      if (is_vertical) {
        x_offset = child.offset.x + child.max_size.x;
        y_offset = parent.offset.y;
      } else {
        x_offset = parent.offset.x;
        y_offset = child.offset.y + child.max_size.y;
      }
    } else {
      if (is_vertical) {
        x_offset = child.offset.x;
        y_offset = child.offset.y + prev_size.y;
      } else {
        x_offset = child.offset.x + prev_size.x;
        y_offset = child.offset.y;
      }
    }

    return Vec2 {x_offset, y_offset};
  }

  constexpr auto compute_size(
      const Vec2 &desired_size,
      const ParentContext &parent)
  {
    const auto &child = parent.child;
    // the space inside the parent without padding
    const auto bounding_box = (parent.size - parent.padding * 2);
    const bool is_vertical = parent.direction == Direction::Vertical;

    if (parent.child_layout.empty()) {
      if (is_vertical) {
        return Vec2 {std::min(desired_size.x, bounding_box.x), desired_size.y};
      } else {
        return Vec2 {desired_size.x, std::min(desired_size.y, bounding_box.y)};
      }
    };

    const auto
        layout_factor = parent.child_layout
                            .items[child.index % parent.child_layout.size()];

    if (is_vertical) {
      return Vec2 {desired_size.x, bounding_box.y * layout_factor};
    } else {
      return Vec2 {bounding_box.x * layout_factor, desired_size.y};
    }
  }

  template <typename T> auto get_layout_rect(const T &element, State &state)
  {
    if (state.parents.empty()) {
      return Rect {{}, element.size()};
    }

    auto &parent = *state.parents.top();

    const auto size = compute_size(element.size(), parent);
    parent.child.max_size = Vec2 {
        std::max(parent.child.max_size.x, size.x),
        std::max(parent.child.max_size.y, size.y)};

    return Rect {parent.child.offset, size};
  }

  constexpr bool mouseover(const Rect &rect, const EventData &event_data)
  {
    auto xa = rect.offset.x;
    auto xb = rect.offset.x + rect.size.x;
    auto ya = rect.offset.y;
    auto yb = rect.offset.y + rect.size.y;

    auto between_x = event_data.mouse_pos.x > xa && event_data.mouse_pos.x < xb;
    auto between_y = event_data.mouse_pos.y > ya && event_data.mouse_pos.y < yb;

    return between_x && between_y ? true : false;
  }

  // forward declaration
  template <typename... T>
  constexpr auto traverse(const std::tuple<T...> &children, State &state);

  template <typename T>
    requires std::is_base_of_v<BaseElement, T>
  constexpr auto process_element(const T &element, State &state)
  {
    Rect rect = get_layout_rect(element, state);

    // handle events
    auto color = element.color();

    // if mouseover()
    //      new elem = handle_mouseover(copy of the element, event data);
    // if input()
    //      new elem = handle_input(copy of the element, event data);

    // elements (like inputs) can keep their state in a map and access it by id

    // if input then
    //     if focus id == this elem id then
    //           add text to text buffer

    if (mouseover(rect, state.event_data)) {
      // event data focus = this elem id (this event changes focus)
      color = 0x008800ff;
    }

    // render
    state.render_data.push(BoxData {rect.offset, rect.size, color});

    // todo: clamp element padding (cannot be larger than half the size in
    // either direction)

    // prepare for children children and traverse them recursively
    if constexpr (requires { element.children(); }) {
      auto next_offset = rect.offset + element.padding();

      state.parents.push(
          ParentContext {
              next_offset,
              rect.size,
              element.padding(),
              element.direction_,
              element.child_layout_,
              ChildContext {next_offset}});
      traverse(element.children(), state);
      state.parents.pop();
    }

    // prepare for next sibling
    if (!state.parents.empty()) {
      auto &parent = *state.parents.top();

      parent.child.offset = compute_next_offset(rect.size, parent);
      parent.child.max_size = reset_max_size(parent);
      parent.child.index++;
    }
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

  constexpr auto init(const auto &root, const EventData &event_data)
  {
    State state {.event_data {event_data}};
    process_element(root, state);

    return state.render_data;
  }
} // namespace tory
