#include "font.h"
#include "helpers.h"
#include "sdl-wrapper.h"
#include <ft2build.h>
#include FT_FREETYPE_H
#include <SDL3/SDL_render.h>
#include <cstdint>
#include <print>

namespace
{
  FT_Library library {nullptr};
  FT_Face face {nullptr};

  void check(bool result)
  {
    if (result) {
      std::println("An error occured.");
    }
  }
} // namespace

void initialize_font_face()
{
  check(FT_Init_FreeType(&library));
  check(FT_New_Face(library, "./assets/font.ttf", 0, &face));
  check(FT_Set_Char_Size(face, 0, 16 * 128, 0, 72));
}

// think about caching strings that arent changed
void draw_text(std::string_view text, Palette &palette, SDL_Renderer *renderer)
{
  Vec2 pen {.y = 100};

  for (const auto &c : text) {
    check(FT_Load_Char(face, c, FT_LOAD_RENDER));

    const auto &bitmap = face->glyph->bitmap;
    Surface surface {bitmap, SDL_PIXELFORMAT_INDEX8};
    surface.set_palette(palette);

    auto texture = SDL_CreateTextureFromSurface(renderer, surface.pointer());

    SDL_FRect rect {
        pen.x + face->glyph->bitmap_left,
        pen.y - face->glyph->bitmap_top,
        static_cast<float>(surface.width),
        static_cast<float>(surface.height)};

    pen.x += face->glyph->advance.x >> 6;

    /*     SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &rect); */

    SDL_RenderTexture(renderer, texture, nullptr, &rect);
    SDL_DestroyTexture(texture);
  }
}
