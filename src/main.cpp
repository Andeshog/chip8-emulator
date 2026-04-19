#include <print>

#include "instructions.hpp"
#include "sdl_handling.hpp"
#include "types.hpp"
#include "utils.hpp"

int main() {
  auto host_result = sdl::init_host();
  if (!host_result) {
    std::println(stderr, "SDL init failed: {}", host_result.error());
    return 1;
  }
  auto host = host_result.value();
  auto state = types::Chip8{};
  for (size_t i = 0; i < display_size; ++i) {
    const auto x = i % display_width;
    const auto y = i / display_width;
    state.display[i] = (x + y) % 2;
  }
  bool quit = false;
  while (!quit) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_EVENT_QUIT) quit = true;
      if (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_ESCAPE) quit = true;
    }

    sdl::render(state, host);
  }

  sdl::shutdown_host(host);
  return 0;
  // update keypad state
  // run N CPU cycles (fetch, decode, execute)
  // check delay timer and sound timer, update if necessary
  // blit display buffer -> window
  // sleep until frame_start + (1 / display_frequency)
}
