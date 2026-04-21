#include "cpu.hpp"

#include <spdlog/spdlog.h>

#include <cstdint>

#include "instructions.hpp"
#include "types.hpp"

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
      if (opcode == 0x00E0) {
        instructions::clear_screen(state);
      } else if (opcode == 0x00EE) {
        instructions::return_from_subroutine(state);
      } else {
        SPDLOG_INFO("Unknown opcode: {:04X} at PC=0x{:04X}", opcode,
                    state.program_counter - instruction_size);
      }
      break;
    case 0x1000:
      instructions::jump_to_address(state, types::nnn{.nnn = nnn});
      break;
    case 0x2000:
      instructions::call_subroutine(state, types::nnn{.nnn = nnn});
      break;
    case 0x3000:
      instructions::skip_if_equal(state, types::xkk{.x = x, .kk = kk});
      break;
    case 0x4000:
      instructions::skip_if_not_equal(state, types::xkk{.x = x, .kk = kk});
      break;
    case 0x5000:
      instructions::skip_if_registers_equal(state, types::xy{.x = x, .y = y});
      break;
    case 0x6000:
      instructions::load_byte_to_register(state, types::xkk{.x = x, .kk = kk});
      break;
    case 0x7000:
      instructions::add_byte_to_register(state, types::xkk{.x = x, .kk = kk});
      break;
    case 0x8000:
      switch (n) {
        case 0x0:
          instructions::copy_registers(state, types::xy{.x = x, .y = y});
          break;
        case 0x1:
          instructions::bitwise_or(state, types::xy{.x = x, .y = y});
          break;
        case 0x2:
          instructions::bitwise_and(state, types::xy{.x = x, .y = y});
          break;
        case 0x3:
          instructions::bitwise_xor(state, types::xy{.x = x, .y = y});
          break;
        case 0x4:
          instructions::add(state, types::xy{.x = x, .y = y});
          break;
        case 0x5:
          instructions::subtract(state, types::xy{.x = x, .y = y});
          break;
        case 0x6:
          instructions::shift_right(state, x);
          break;
        case 0x7:
          instructions::subtract_reverse(state, types::xy{.x = x, .y = y});
          break;
        case 0xE:
          instructions::shift_left(state, x);
          break;
      }
      break;
    case 0x9000:
      instructions::skip_if_registers_not_equal(state,
                                                types::xy{.x = x, .y = y});
      break;
    case 0xA000:
      instructions::load_address_to_index_register(state,
                                                   types::nnn{.nnn = nnn});
      break;
    case 0xB000:
      instructions::jump_with_offset(state, types::nnn{.nnn = nnn});
      break;
    case 0xC000:
      instructions::random(state, types::xkk{.x = x, .kk = kk});
      break;
    case 0xD000:
      instructions::draw_sprite(state, types::xy{.x = x, .y = y},
                                types::n{.n = n});
      break;
    case 0xE000:
      switch (kk) {
        case 0x9E:
          instructions::skip_if_key_pressed(state, x);
          break;
        case 0xA1:
          instructions::skip_if_key_not_pressed(state, x);
          break;
        default:
          SPDLOG_INFO("Unknown opcode: {:04X} at PC=0x{:04X}", opcode,
                      state.program_counter - instruction_size);
          break;
      }
      break;
    case 0xF000:
      switch (kk) {
        case 0x07:
          instructions::set_register_to_delay_timer_value(state, x);
          break;
        case 0x0A:
          instructions::wait_for_key(state, x);
          break;
        case 0x15:
          instructions::set_delay_timer_value_to_register(state, x);
          break;
        case 0x18:
          instructions::set_sound_timer_value_to_register(state, x);
          break;
        case 0x1E:
          instructions::add_to_index_register(state, x);
          break;
        case 0x29:
          instructions::set_sprite_location(state, x);
          break;
        case 0x33:
          instructions::store_bcd(state, x);
          break;
        case 0x55:
          instructions::store_registers(state, x);
          break;
        case 0x65:
          instructions::load_registers(state, x);
          break;
        default:
          SPDLOG_INFO("Unknown opcode: {:04X} at PC=0x{:04X}", opcode,
                      state.program_counter - instruction_size);
          break;
      }
      break;
    default:
      SPDLOG_INFO("Unknown opcode: {:04X} at PC=0x{:04X}", opcode,
                  state.program_counter - instruction_size);
      break;
  }
}
