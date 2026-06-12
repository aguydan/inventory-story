#include <SDL3/SDL_events.h>
#define SDL_MAIN_USE_CALLBACKS 1

#include "test.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <variant>

SDL_Window *window {nullptr};
SDL_Renderer *renderer {nullptr};

void check(bool result)
{
  if (!result) {
    SDL_Log("Couldnt do anything: %s", SDL_GetError());
  }
}

constexpr auto tree = tory::HBox {
    {.size {500, 500}, .padding {30, 30}, .color = 0xFFFF00FF},
    tory::BaseElement {{.size {20, 20}, .padding {30, 30}}},
    tory::VBox {
        {.size {500, 100}, .padding {20, 20}, .color = 0x00FF00FF},
        tory::BaseElement {{.size {20, 20}, .padding {30, 30}}},
        tory::BaseElement {{.size {20, 20}, .padding {30, 30}}},
        "dyn",
        "pun"},
    tory::Button {{.size {20, 20}, .padding {30, 30}}, "hello"},
    tory::Button {{.size {20, 20}, .padding {30, 30}}, "hello"},
    "dynamic root",
    "dynamic root 4",
};

constexpr auto render_data = init(tree);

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

  // auto dynamic_tree = ....
  //
  // register_tree(dynamic_root, dynamic_tree); <- will add the tree to a hash
  // map by the key

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent([[maybe_unused]] void *appstate, SDL_Event *event)
{
  switch (event->type) {
    case SDL_EVENT_QUIT: {
      return SDL_APP_SUCCESS;
    }
    case SDL_EVENT_MOUSE_BUTTON_DOWN: {
      // iterate over the dynamic tree to find what coordinates hit
      //
      // since the dynamic tree is not const, should i just update the size and
      // position of the elements to not store this data anywhere else?
      break;
    }
  }

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate([[maybe_unused]] void *appstate)
{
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

  SDL_RenderPresent(renderer);
  SDL_Delay(100);

  return SDL_APP_CONTINUE;
}

void SDL_AppQuit(
    [[maybe_unused]] void *appstate,
    [[maybe_unused]] SDL_AppResult result)
{}
