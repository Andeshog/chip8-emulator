#ifndef CHIP8_EMULATOR_SDL_HANDLING_HPP
#define CHIP8_EMULATOR_SDL_HANDLING_HPP

#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>

#include <expected>
#include <string>

#include "types.hpp"

namespace sdl {

static constexpr auto scale = 25;  // scale factor for enlarging the display

struct Host {
  SDL_Window* window = nullptr;
  SDL_Renderer* renderer = nullptr;
  SDL_Texture* texture = nullptr;
};

std::expected<Host, std::string> init_host();
void shutdown_host(Host& host);
void render(types::Chip8& state, Host& host);
int map_key(SDL_Keycode k);

}  // namespace sdl

#endif  // CHIP8_EMULATOR_SDL_HANDLING_HPP
