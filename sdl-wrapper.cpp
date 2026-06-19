#include "sdl-wrapper.h"
#include <SDL3/SDL_pixels.h>
#include <ft2build.h>
#include FT_FREETYPE_H

Palette::Palette(int num_colors) { palette_ = SDL_CreatePalette(num_colors); }
Palette::Palette(const Palette &other)
{
  palette_ = SDL_CreatePalette(other.palette_->ncolors);
  *palette_ = *other.palette_;
}

Palette &Palette::operator=(const Palette &other)
{
  *palette_ = *other.palette_;
  return *this;
}

Palette::~Palette() { SDL_DestroyPalette(palette_); }

SDL_Palette *Palette::pointer() { return palette_; }

template <std::size_t N>
void Palette::set_colors(const std::array<SDL_Color, N> &colors)
{
  SDL_SetPaletteColors(palette_, colors.data(), 0, N);
};

void Palette::set_default()
{
  std::array<SDL_Color, 256> colors {};

  for (std::size_t i = 0; i < colors.size(); i++) {
    colors[i].r = colors[i].g = colors[i].b = i;
  }

  set_colors(colors);
}

Surface::Surface(int width, int height, SDL_PixelFormat pixel_format) {}

Surface::Surface(const FT_Bitmap &bitmap, SDL_PixelFormat pixel_format)
{
  surface_ = SDL_CreateSurfaceFrom(
      bitmap.width, bitmap.rows, pixel_format, bitmap.buffer, bitmap.pitch);
  width = surface_->w;
  height = surface_->h;
}

Surface::Surface(const Surface &other)
{
  surface_ = SDL_CreateSurface(
      other.surface_->w, other.surface_->h, other.surface_->format);
  *surface_ = *other.surface_;
}

Surface &Surface::operator=(const Surface &other)
{
  *surface_ = *other.surface_;
  return *this;
}

Surface::~Surface() { SDL_DestroySurface(surface_); }

SDL_Surface *Surface::pointer() { return surface_; }

void Surface::set_palette(Palette &palette)
{
  SDL_SetSurfacePalette(surface_, palette.pointer());
};
