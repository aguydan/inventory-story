#define SDL_MAIN_USE_CALLBACKS 1

#include "font.h"
#include "sdl-wrapper.h"
#include "state.h"
#include "ui.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <variant>

namespace
{
  SDL_Window *window {nullptr};
  SDL_Renderer *renderer {nullptr};
  Palette palette {256};

  auto tree = tory::HBox {
      {.size {1280, 720}, .padding {30, 30}, .color = 0},
      {0.2f, 0.8f},
      4,
      tory::BaseElement {{.size {20, 20}, .padding {30, 30}}},
      tory::VBox {
          {.size {500, 100}, .padding {20, 20}, .color = 0},
          tory::BaseElement {{.size {20, 20}, .padding {30, 30}}},
          tory::BaseElement {{.size {20, 20}, .padding {30, 30}}},
      },
      tory::Button {{.size {20, 20}, .padding {30, 30}}, "hello"},
      tory::Button {{.size {60, 20}, .padding {30, 30}}, "hello"},
      tory::Button {{.size {60, 80}, .padding {40, 30}}, "hello"},
  };

  tory::EventData event_data {};

  void check(bool result)
  {
    if (!result) {
      SDL_Log("Couldnt do anything: %s", SDL_GetError());
    }
  }
} // namespace

SDL_AppResult SDL_AppInit(
    [[maybe_unused]] void **appstate,
    [[maybe_unused]] int argc,
    [[maybe_unused]] char **argv)
{
  initialize_font_face();
  palette.set_default();

  check(SDL_SetAppMetadata("inventory-story", "1.0", nullptr));

  check(SDL_Init(SDL_INIT_VIDEO));
  check(SDL_CreateWindowAndRenderer(
      "inventory-story", 1280, 720, SDL_WINDOW_RESIZABLE, &window, &renderer));

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent([[maybe_unused]] void *appstate, SDL_Event *event)
{
  switch (event->type) {
    case SDL_EVENT_QUIT: {
      return SDL_APP_SUCCESS;
    }
    case SDL_EVENT_MOUSE_BUTTON_DOWN: {
      event_data.mouse_pos = Vec2 {event->button.x, event->button.y};
      break;
    }
  }

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate([[maybe_unused]] void *appstate)
{
  auto render_data = init(tree, event_data);

  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
  SDL_RenderClear(renderer);

  for (std::size_t i = 0; i < render_data.index; i++) {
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
        render_data.items[i]);
  }

  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
  draw_text("I have news for you, you must obey me", palette, renderer);
  SDL_RenderPresent(renderer);
  SDL_Delay(16);

  return SDL_APP_CONTINUE;
}

void SDL_AppQuit(
    [[maybe_unused]] void *appstate,
    [[maybe_unused]] SDL_AppResult result)
{}
