#pragma once
#include "command.h"
#include "helpers.h"

// State of the current parent
struct Parent
{
  Vec2 size {};
  Vec2 padding {};
  Stack<float> child_layout {};
  std::size_t child_count {};
};

// State of the current children
struct Own
{
  Vec2 offset {};       // into parent
  std::size_t index {}; // into parent
};

struct State
{
  Stack<Parent> parent {};
  Stack<Own> own {};
  Stack<RenderData> commands {}; // commands to pass to the renderer
};
