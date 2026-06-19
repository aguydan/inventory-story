#pragma once
#include "sdl-wrapper.h"
#include <SDL3/SDL_render.h>
#include <cstdint>
#include <string_view>

void initialize_font_face();
void draw_text(std::string_view text, Palette &palette, SDL_Renderer *renderer);
