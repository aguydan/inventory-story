#pragma once
#include "helpers.h"
#include <iostream>
#include <variant>

struct BaseRenderData
{
  Vec2 position {};
  Vec2 size {};
  Color color {};

  // redo in terms of std println
  friend std::ostream &operator<<(
      std::ostream &os,
      const BaseRenderData &command)
  {
    os << "{ position: { " << command.position.x << ", " << command.position.y
       << " }, size: { " << command.size.x << ", " << command.size.y << " } }";

    return os;
  }
};

struct BoxData : BaseRenderData
{};

struct ButtonData : BaseRenderData
{};

using RenderData = std::variant<BaseRenderData, BoxData, ButtonData>;
