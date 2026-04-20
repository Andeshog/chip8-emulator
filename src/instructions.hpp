#ifndef CHIP8_EMULATOR_INSTRUCTIONS_HPP
#define CHIP8_EMULATOR_INSTRUCTIONS_HPP

#include "types.hpp"

namespace instructions {
// 00E0 - CLS: Clear the display.
void clear_screen(types::Chip8& state);
// 00EE - RET: Return from a subroutine
void return_from_subroutine(types::Chip8& state);
// 1nnn - JP addr: Jump to location nnn.
void jump_to_address(types::Chip8& state, types::nnn instruction);
// 2nnn - CALL addr: Call subroutine at nnn.
void call_subroutine(types::Chip8& state, types::nnn instruction);
// 3xnn - SE Vx, byte: Skip next instruction if Vx = kk.
void skip_if_equal(types::Chip8& state, types::xkk instruction);
// 4xnn - SNE Vx, byte: Skip next instruction if Vx != kk.
void skip_if_not_equal(types::Chip8& state, types::xkk instruction);
// 5xy0 - SE Vx, Vy: Skip next instruction if Vx = Vy.
void skip_if_registers_equal(types::Chip8& state, types::xy instruction);
// 6xnn - LD Vx, byte: Set Vx = kk.
void load_byte_to_register(types::Chip8& state, types::xkk instruction);
// 7xnn - ADD Vx, byte: Set Vx = Vx + kk.
void add_byte_to_register(types::Chip8& state, types::xkk instruction);
// 9xy0 - SNE Vx, Vy: Skip next instruction if Vx != Vy.
void skip_if_registers_not_equal(types::Chip8& state, types::xy instruction);
// Annn - LD I, addr: Set I = nnn.
void load_address_to_index_register(types::Chip8& state,
                                    types::nnn instruction);
// Dxyn - DRW Vx, Vy, nibble: Display n-byte sprite starting at memory location
// I at (Vx, Vy), set VF = collision.
void draw_sprite(types::Chip8& state, types::xy instruction,
                 types::n instruction_n);
}  // namespace instructions

#endif  // CHIP8_EMULATOR_INSTRUCTIONS_HPP
