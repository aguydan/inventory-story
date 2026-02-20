#define SDL_MAIN_USE_CALLBACKS 1

#include "ui.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <variant>

SDL_Window *window {nullptr};
SDL_Renderer *renderer {nullptr};

/* constexpr SDL_Color hex_to_rgba(std::uint32_t color)
{
  Uint8 r {static_cast<Uint8>((color >> 24) & 0xff)};
  Uint8 g {static_cast<Uint8>((color >> 16) & 0xff)};
  Uint8 b {static_cast<Uint8>((color >> 8) & 0xff)};
  Uint8 a {static_cast<Uint8>(color & 0xff)};

  return {r, g, b, a};
} */

void check(bool result)
{
  if (!result) {
    SDL_Log("Couldnt do anything: %s", SDL_GetError());
  }
}

constexpr auto commands = init(
    Box {
        {{.size {500, 600},
          .padding {30, 30},
          .color {0x303f40ff},
          .child_layout {.6f, .2f}},
         Direction::Vertical},
        Box {
            {{.size {70, 200}, .padding {10, 0}, .color {0x335861ff}}},
        },
        Box {
            {{.size {275, 50}, .padding {0, 0}, .color {0x335861ff}}},
        },
        Box {
            {{.size {170, 60}, .padding {0, 0}, .color {0x335861ff}}},
        },
        Box {
            {{.size {170, 20}, .padding {0, 0}, .color {0x335861ff}}},
        },
        Box {
            {{.size {170, 100}, .padding {0, 0}, .color {0x335861ff}}},
        },
        Box {
            {{.size {60, 10}, .padding {0, 0}, .color {0x335861ff}}},
        },
        Box {
            {{.size {170, 300}, .padding {0, 0}, .color {0x335861ff}}},
        },
        Box {
            {{.size {170, 300}, .padding {0, 0}, .color {0x335861ff}}},
        },
    });

SDL_AppResult SDL_AppInit(
    [[maybe_unused]] void **appstate,
    [[maybe_unused]] int argc,
    [[maybe_unused]] char **argv)
{
  check(SDL_SetAppMetadata("inventory-story", "1.0", nullptr));

  check(SDL_Init(SDL_INIT_VIDEO));
  check(SDL_CreateWindowAndRenderer(
      "inventory-story", 1280, 720, SDL_WINDOW_RESIZABLE, &window, &renderer));
  check(SDL_SetRenderLogicalPresentation(
      renderer, 1280, 720, SDL_LOGICAL_PRESENTATION_LETTERBOX));

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent([[maybe_unused]] void *appstate, SDL_Event *event)
{
  if (event->type == SDL_EVENT_QUIT) {
    return SDL_APP_SUCCESS;
  }

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate([[maybe_unused]] void *appstate)
{
  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
  SDL_RenderClear(renderer);

  for (std::size_t i = 0; i < commands.index; i++) {
    std::visit(
        [](const auto &command) {
          const SDL_FRect rect {
              command.position.x,
              command.position.y,
              command.size.x,
              command.size.y};

          const SDL_FRect border {
              rect.x + 2,
              rect.y + 2,
              rect.w - 4,
              rect.h - 4,
          };

          SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
          SDL_RenderFillRect(renderer, &rect);

          SDL_SetRenderDrawColor(
              renderer,
              command.color.r,
              command.color.g,
              command.color.b,
              command.color.a);
          SDL_RenderFillRect(renderer, &border);
        },
        commands.items[i]);
  }

  SDL_RenderPresent(renderer);
  SDL_Delay(100);

  return SDL_APP_CONTINUE;
}

void SDL_AppQuit(
    [[maybe_unused]] void *appstate,
    [[maybe_unused]] SDL_AppResult result)
{
}
