#pragma once
#include "command.h"
#include "helpers.h"
#include "map.h"
#include <cstdint>

namespace tory
{
  // State of the current parent
  struct Parent
  {
    Vec2 offset {};
    Vec2 size {};
    Vec2 padding {};
    Direction direction {Direction::Vertical};
    Stack<float> child_layout {};
  };

  // State of the current children
  struct Own
  {
    Vec2 offset {};           // into parent
    std::size_t index {};     // into parent
    Vec2 max_sibling_size {}; // maximum size of an element's sibling in the row
                              // or column
  };

  struct State
  {
    Map<std::string_view, Parent>
        contexts {}; // stored for later when accessed by dynamic elements
    Stack<Parent> parent {};
    Stack<Own> own {};
    Stack<RenderData> render_data {}; // data to pass to the renderer
  };
} // namespace tory
