#include "cpu.hpp"

#include <spdlog/spdlog.h>

#include <cstdint>

#include "instructions.hpp"

void cpu_cycle(types::Chip8& state) {
  // fetch, read two bytes from memory at the program counter
  // combine them into a single 16-bit opcode
  const uint16_t opcode = (state.memory[state.program_counter] << 8) |
                          state.memory[state.program_counter + 1];
  state.program_counter += instruction_size;
  // check first nibble to determine instruction type
  // mask opcode with 0xF000 to get the first nibble
  // 0xF000 = 1111 0000 0000 0000 in binary, so this will keep only the first
  // nibble and set the rest to 0 bits
  const auto first_nibble = opcode & 0xF000;

  // extract x, y, n, kk, nnn from the opcode for use in instructions
  const uint8_t x = (opcode & 0x0F00) >> 8;
  const uint8_t y = (opcode & 0x00F0) >> 4;
  const uint8_t n = opcode & 0x000F;
  const uint8_t kk = opcode & 0x00FF;
  const uint16_t nnn = opcode & 0x0FFF;
  // Switch on the first nibble to determine which instruction family to execute
  switch (first_nibble) {
    case 0x0000:
      // 00E0 - CLS: Clear the display.
      if (opcode == 0x00E0) {
        instructions::clear_screen(state);
      }
      break;
    case 0x1000:
      // 1nnn - JP addr: Jump to location nnn.
      instructions::jump_to_address(state, types::nnn{.nnn = nnn});
      break;
    case 0x3000:
      // 3xnn - SE Vx, byte: Skip next instruction if Vx = kk.
      instructions::skip_if_equal(state, types::xkk{.x = x, .kk = kk});
      break;
    case 0x4000:
      // 4xnn - SNE Vx, byte: Skip next instruction if Vx != kk.
      instructions::skip_if_not_equal(state, types::xkk{.x = x, .kk = kk});
      break;
    case 0x5000:
      // 5xy0 - SE Vx, Vy: Skip next instruction if Vx = Vy.
      instructions::skip_if_registers_equal(state, types::xy{.x = x, .y = y});
      break;
    case 0x6000:
      // 6xnn - LD Vx, byte: Set Vx = kk.
      instructions::load_byte_to_register(state, types::xkk{.x = x, .kk = kk});
      break;
    case 0x7000:
      // 7xnn - ADD Vx, byte: Set Vx = Vx + kk.
      instructions::add_byte_to_register(state, types::xkk{.x = x, .kk = kk});
      break;
    case 0xA000:
      // Annn - LD I, addr: Set I = nnn.
      instructions::load_address_to_index_register(state,
                                                   types::nnn{.nnn = nnn});
      break;
    case 0xD000:
      // Dxyn - DRW Vx, Vy, nibble: Display n-byte sprite
      instructions::draw_sprite(state, types::xy{.x = x, .y = y},
                                types::n{.n = n});
      break;
    default:
      SPDLOG_INFO("Unknown opcode: {:04X} at PC=0x{:04X}", opcode,
                  state.program_counter - instruction_size);
      break;
  }
}
