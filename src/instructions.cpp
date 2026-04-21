#include "instructions.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <random>

#include "types.hpp"

namespace {
std::mt19937 rng{std::random_device{}()};
std::uniform_int_distribution<int> byte_dist{0, 255};
}  // namespace

void instructions::clear_screen(types::Chip8& state) {
  std::ranges::fill(state.display, 0);
}

void instructions::return_from_subroutine(types::Chip8& state) {
  assert(state.stack_pointer > 0 && "stack underflow");
  --state.stack_pointer;
  state.program_counter = state.stack[state.stack_pointer];
}

void instructions::jump_to_address(types::Chip8& state,
                                   types::nnn instruction) {
  state.program_counter = instruction.nnn;
}

void instructions::call_subroutine(types::Chip8& state,
                                   types::nnn instruction) {
  assert(state.stack_pointer < state.stack.size() && "stack overflow");
  state.stack[state.stack_pointer] = state.program_counter;
  ++state.stack_pointer;
  state.program_counter = instruction.nnn;
}

void instructions::skip_if_equal(types::Chip8& state, types::xkk instruction) {
  if (state.general_purpose_registers[instruction.x] == instruction.kk) {
    state.program_counter += instruction_size;  // skip next instruction
  }
}

void instructions::skip_if_not_equal(types::Chip8& state,
                                     types::xkk instruction) {
  if (state.general_purpose_registers[instruction.x] != instruction.kk) {
    state.program_counter += instruction_size;  // skip next instruction
  }
}

void instructions::skip_if_registers_equal(types::Chip8& state,
                                           types::xy instruction) {
  if (state.general_purpose_registers[instruction.x] ==
      state.general_purpose_registers[instruction.y]) {
    state.program_counter += instruction_size;  // skip next instruction
  }
}

void instructions::load_byte_to_register(types::Chip8& state,
                                         types::xkk instruction) {
  state.general_purpose_registers[instruction.x] = instruction.kk;
}

void instructions::add_byte_to_register(types::Chip8& state,
                                        types::xkk instruction) {
  const auto& x = instruction.x;
  const auto& kk = instruction.kk;
  const auto sum = state.general_purpose_registers[x] + kk;
  state.general_purpose_registers[x] = sum;
}

void instructions::copy_registers(types::Chip8& state, types::xy instruction) {
  state.general_purpose_registers[instruction.x] =
      state.general_purpose_registers[instruction.y];
}

void instructions::bitwise_or(types::Chip8& state, types::xy instruction) {
  state.general_purpose_registers[instruction.x] =
      state.general_purpose_registers[instruction.x] |
      state.general_purpose_registers[instruction.y];
}

void instructions::bitwise_and(types::Chip8& state, types::xy instruction) {
  state.general_purpose_registers[instruction.x] =
      state.general_purpose_registers[instruction.x] &
      state.general_purpose_registers[instruction.y];
}

void instructions::bitwise_xor(types::Chip8& state, types::xy instruction) {
  state.general_purpose_registers[instruction.x] =
      state.general_purpose_registers[instruction.x] ^
      state.general_purpose_registers[instruction.y];
}

void instructions::add(types::Chip8& state, types::xy instruction) {
  const uint16_t sum = state.general_purpose_registers[instruction.x] +
                       state.general_purpose_registers[instruction.y];
  const uint8_t carry = (sum > 0xFF) ? 1 : 0;
  state.general_purpose_registers[instruction.x] = sum & 0xFF;
  state.general_purpose_registers[0xF] = carry;
}

void instructions::subtract(types::Chip8& state, types::xy instruction) {
  const uint8_t not_borrow = (state.general_purpose_registers[instruction.x] >=
                              state.general_purpose_registers[instruction.y])
                                 ? 1
                                 : 0;
  state.general_purpose_registers[instruction.x] -=
      state.general_purpose_registers[instruction.y];
  state.general_purpose_registers[0xF] = not_borrow;
}

void instructions::shift_right(types::Chip8& state, uint8_t x) {
  const uint8_t bit = state.general_purpose_registers[x] & 0x1;
  state.general_purpose_registers[x] >>= 1;
  state.general_purpose_registers[0xF] = bit;
}

void instructions::subtract_reverse(types::Chip8& state,
                                    types::xy instruction) {
  const uint8_t not_borrow = (state.general_purpose_registers[instruction.y] >=
                              state.general_purpose_registers[instruction.x])
                                 ? 1
                                 : 0;
  state.general_purpose_registers[instruction.x] =
      state.general_purpose_registers[instruction.y] -
      state.general_purpose_registers[instruction.x];
  state.general_purpose_registers[0xF] = not_borrow;
}

void instructions::shift_left(types::Chip8& state, uint8_t x) {
  const uint8_t bit = (state.general_purpose_registers[x] & 0x80) >> 7;
  state.general_purpose_registers[x] <<= 1;
  state.general_purpose_registers[0xF] = bit;
}

void instructions::skip_if_registers_not_equal(types::Chip8& state,
                                               types::xy instruction) {
  if (state.general_purpose_registers[instruction.x] !=
      state.general_purpose_registers[instruction.y]) {
    state.program_counter += instruction_size;
  }
}

void instructions::load_address_to_index_register(types::Chip8& state,
                                                  types::nnn instruction) {
  state.index_register = instruction.nnn;
}

void instructions::jump_with_offset(types::Chip8& state,
                                    types::nnn instruction) {
  const uint8_t x = (instruction.nnn & 0xF00) >> 8;
  state.program_counter = instruction.nnn + state.general_purpose_registers[x];
}

void instructions::random(types::Chip8& state, types::xkk instruction) {
  const uint8_t random_byte = static_cast<uint8_t>(byte_dist(rng));
  state.general_purpose_registers[instruction.x] = random_byte & instruction.kk;
}

void instructions::draw_sprite(types::Chip8& state, types::xy instruction_xy,
                               types::n instruction_n) {
  const auto x =
      state.general_purpose_registers[instruction_xy.x] % display_width;
  const auto y =
      state.general_purpose_registers[instruction_xy.y] % display_height;
  assert(instruction_n.n <= 15 && "n must be a 4-bit value (0 to 15)");
  assert(state.index_register + instruction_n.n <= ram_size &&
         "sprite data must fit within memory");
  state.general_purpose_registers[0xF] = 0;  // reset collision flag
  for (int row = 0; row < instruction_n.n; ++row) {
    auto sprite_byte = state.memory[state.index_register + row];
    auto py = y + row;
    if (py >= display_height) {
      break;  // clip bottom
    }
    for (int col = 0; col < 8; ++col) {
      if ((sprite_byte & (0x80 >> col)) != 0) {
        auto px = x + col;
        if (px >= display_width) {
          break;  // clip right
        }
        assert(py * display_width + px < display_size &&
               "pixel index must be within display bounds");
        auto& pixel = state.display[py * display_width + px];
        if (pixel == 1) {
          state.general_purpose_registers[0xF] = 1;  // set collision flag
        }
        pixel ^= 1;  // XOR the pixel
      }
    }
  }
  state.draw_flag = true;
}

void instructions::skip_if_key_pressed(types::Chip8& state, uint8_t x) {
  if (state.keypad[state.general_purpose_registers[x] & 0xF]) {
    state.program_counter += instruction_size;
  }
}

void instructions::skip_if_key_not_pressed(types::Chip8& state, uint8_t x) {
  if (!state.keypad[state.general_purpose_registers[x] & 0xF]) {
    state.program_counter += instruction_size;
  }
}

void instructions::set_register_to_delay_timer_value(types::Chip8& state,
                                                     uint8_t x) {
  state.general_purpose_registers[x] = state.delay_timer;
}

void instructions::wait_for_key(types::Chip8& state, uint8_t x) {
  if (state.waiting_for_key == -1) {
    for (uint8_t k = 0; k < num_keys; ++k) {
      if (state.keypad[k]) {
        state.waiting_for_key = static_cast<int8_t>(k);
        break;
      }
    }
    state.program_counter -= instruction_size;  // re-execute next cycle
    return;
  }

  if (!state.keypad[state.waiting_for_key]) {
    state.general_purpose_registers[x] =
        static_cast<uint8_t>(state.waiting_for_key);
    state.waiting_for_key = -1;
  } else {
    state.program_counter -= instruction_size;  // still held
  }
}

void instructions::set_delay_timer_value_to_register(types::Chip8& state,
                                                     uint8_t x) {
  state.delay_timer = state.general_purpose_registers[x];
}

void instructions::set_sound_timer_value_to_register(types::Chip8& state,
                                                     uint8_t x) {
  state.sound_timer = state.general_purpose_registers[x];
}

void instructions::add_to_index_register(types::Chip8& state, uint8_t x) {
  state.index_register += state.general_purpose_registers[x];
}

void instructions::set_sprite_location(types::Chip8& state, uint8_t x) {
  state.index_register =
      fontset_start + (state.general_purpose_registers[x] & 0xF) * 5;
}

void instructions::store_bcd(types::Chip8& state, uint8_t x) {
  assert(state.index_register + 2 < ram_size && "BCD write out of bounds");
  const uint8_t value = state.general_purpose_registers[x];
  state.memory[state.index_register + 0] = value / 100;
  state.memory[state.index_register + 1] = (value / 10) % 10;
  state.memory[state.index_register + 2] = value % 10;
}

void instructions::store_registers(types::Chip8& state, uint8_t x) {
  assert(state.index_register + x < ram_size &&
         "store_registers out of bounds");
  for (uint8_t i = 0; i <= x; ++i) {
    state.memory[state.index_register + i] = state.general_purpose_registers[i];
  }
}

void instructions::load_registers(types::Chip8& state, uint8_t x) {
  assert(state.index_register + x < ram_size && "load_registers out of bounds");
  for (uint8_t i = 0; i <= x; ++i) {
    state.general_purpose_registers[i] = state.memory[state.index_register + i];
  }
}
