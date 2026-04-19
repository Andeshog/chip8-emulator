#include "sdl_handling.hpp"

#include <SDL3/SDL_render.h>

#include <expected>

#include "types.hpp"

std::expected<sdl::Host, std::string> sdl::init_host() {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    return std::unexpected(SDL_GetError());
  }
  auto host = Host{};
  if (!SDL_CreateWindowAndRenderer("Chip-8 Emulator", display_width * scale,
                                   display_height * scale, 0, &host.window,
                                   &host.renderer)) {
    return std::unexpected(SDL_GetError());
  }

  // Nearest neighbor scaling
  SDL_SetRenderLogicalPresentation(host.renderer, display_width, display_height,
                                   SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);

  host.texture = SDL_CreateTexture(host.renderer, SDL_PIXELFORMAT_RGBA8888,
                                   SDL_TEXTUREACCESS_STREAMING, display_width,
                                   display_height);

  SDL_SetTextureScaleMode(host.texture, SDL_ScaleMode::SDL_SCALEMODE_NEAREST);

  return host;
}
