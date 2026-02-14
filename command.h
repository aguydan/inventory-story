#pragma once
#include "helpers.h"
#include <iostream>
#include <variant>

struct BaseCommand
{
  Vec2 position {};
  Vec2 size {};

  friend std::ostream &operator<<(std::ostream &os, const BaseCommand &command)
  {
    os << "{ position: { " << command.position.x << ", " << command.position.y
       << " }, size: { " << command.size.x << ", " << command.size.y << " } }";

    return os;
  }
};

struct BoxCommand : BaseCommand
{};

struct ButtonCommand : BaseCommand
{};

using Command = std::variant<BaseCommand, BoxCommand, ButtonCommand>;
