#pragma once
#include "command.h"
#include "helpers.h"
#include "map.h"
#include <cstdint>

// why do we even need two objects? why cant we track everything inside parent
// rename it to parent context
// each group of objects will have it own parent context

namespace tory
{
  struct Rect
  {
    Vec2 offset {}; // position of the rect relative to the window
    Vec2 size {};
  };

  // State of the current child
  struct ChildContext
  {
    Vec2 offset {};       // into parent
    std::size_t index {}; // into parent
    Vec2 max_size {};     // maximum size of a child in a row
                          // or a column (depending on parent's direction)
  };

  // State of the current parent
  struct ParentContext
  {
    Vec2 offset {};
    Vec2 size {};
    Vec2 padding {};
    Direction direction {Direction::Vertical};
    Stack<float> child_layout {};
    ChildContext child {};
  };

  struct EventData
  {
    bool mouse_down {false};
    bool mouse_pressed {false};
    Vec2 mouse_pos {};
  };

  struct State
  {
    Stack<ParentContext> parents {};
    Stack<RenderData> render_data {}; // data to pass to the renderer
    EventData event_data {};
  };
} // namespace tory
