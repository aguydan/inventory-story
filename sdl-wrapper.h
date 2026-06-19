#pragma once
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_surface.h>
#include <ft2build.h>
#include FT_FREETYPE_H
#include <array>

class Palette
{
public:
  explicit Palette(int num_colors);

  Palette(const Palette &other);
  Palette &operator=(const Palette &other);

  ~Palette();

  SDL_Palette *pointer();
  template <std::size_t N>
  void set_colors(const std::array<SDL_Color, N> &colors);
  void set_default();

private:
  SDL_Palette *palette_ {};
};

class Surface
{
public:
  int width {};
  int height {};

  explicit Surface(int width, int height, SDL_PixelFormat pixel_format);
  // get rid of auto! concepts?
  explicit Surface(const FT_Bitmap &bitmap, SDL_PixelFormat pixel_format);

  Surface(const Surface &other);
  Surface &operator=(const Surface &other);

  ~Surface();

  SDL_Surface *pointer();
  void set_palette(Palette &palette);

private:
  SDL_Surface *surface_ {};
};
