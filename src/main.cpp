#include <spdlog/spdlog.h>

#include <chrono>

#include "cpu.hpp"
#include "instructions.hpp"
#include "sdl_handling.hpp"
#include "types.hpp"
#include "utils.hpp"

int main() {
  auto host_result = sdl::init_host();
  if (!host_result) {
    SPDLOG_ERROR("SDL init failed: {}", host_result.error());
    return 1;
  }
  auto host = host_result.value();
  auto state = types::Chip8{};
  load_fontset_into_memory(state);
  auto rom = load_rom_from_file(ROM_PATH);
  if (!rom) {
    SPDLOG_ERROR("Failed to load ROM: {}", rom.error());
    sdl::shutdown_host(host);
    return 1;
  }
  load_rom_into_memory(state, *rom);

  using namespace std::chrono_literals;
  constexpr auto cycles_per_frame =
      cpu_instruction_frequency / display_frequency;
  constexpr auto frame_duration =
      1'000'000us / display_frequency;  // microseconds
  SPDLOG_INFO(
      "Cycles per frame={}, frame_duration={}ms", cycles_per_frame,
      std::chrono::duration_cast<std::chrono::milliseconds>(frame_duration)
          .count());
  bool quit = false;
  while (!quit) {
    const auto frame_start = std::chrono::steady_clock::now();
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_EVENT_QUIT) {
        quit = true;
      }
      if (e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_ESCAPE) {
        quit = true;
      }
      if (e.type == SDL_EVENT_KEY_DOWN) {
        int k = sdl::map_key(e.key.key);
        if (k >= 0) {
          state.keypad[k] = true;
        }
      }
      if (e.type == SDL_EVENT_KEY_UP) {
        int k = sdl::map_key(e.key.key);
        if (k >= 0) {
          state.keypad[k] = false;
        }
      }
    }
    for (int i = 0; i < cycles_per_frame; ++i) {
      cpu_cycle(state);
    }
    if (state.delay_timer > 0) {
      --state.delay_timer;
    }
    if (state.sound_timer > 0) {
      --state.sound_timer;
    }
    if (state.draw_flag) {
      sdl::render(state, host);
      state.draw_flag = false;
    }

    std::this_thread::sleep_until(frame_start + frame_duration);
  }

  sdl::shutdown_host(host);
  return 0;
}
