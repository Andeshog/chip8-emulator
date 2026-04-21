#ifndef CHIP8_EMULATOR_INSTRUCTIONS_HPP
#define CHIP8_EMULATOR_INSTRUCTIONS_HPP

#include <cstdint>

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
// 8xy0 - LD Vx, Vy: Set Vx = Vy.
void copy_registers(types::Chip8& state, types::xy instruction);
// 8xy1 - OR Vx, Vy: Set Vx = Vy OR Vy.
void bitwise_or(types::Chip8& state, types::xy instruction);
// 8xy2 - AND Vx, Vy: Set Vx = Vx AND Vy.
void bitwise_and(types::Chip8& state, types::xy instruction);
// 8xy3 - XOR Vx, Vy: Set Vx = Vx XOR Vy.
void bitwise_xor(types::Chip8& state, types::xy instruction);
// 8xy4 - ADD Vx, Vy: Set Vx = Vx + Vy, set VF = carry.
void add(types::Chip8& state, types::xy instruction);
// 8xy5 - SUB Vx, Vy: Set Vx = Vx - Vy, set VD = NOT borrow.
void subtract(types::Chip8& state, types::xy instruction);
// 8xy6 - SHR Vx {, Vy}: Set Vx = Vx SHR 1.
void shift_right(types::Chip8& state, uint8_t x);
// 8xy7 - SUBN Vx, Vy: Set Vx = Vy, set VF = NOT borrow.
void subtract_reverse(types::Chip8& state, types::xy instruction);
// 8xyE - SHL Vx {, V}: Set Vx = Vx SHL 1.
void shift_left(types::Chip8& state, uint8_t x);
// 9xy0 - SNE Vx, Vy: Skip next instruction if Vx != Vy.
void skip_if_registers_not_equal(types::Chip8& state, types::xy instruction);
// Annn - LD I, addr: Set I = nnn.
void load_address_to_index_register(types::Chip8& state,
                                    types::nnn instruction);
// Bnnn - JP V0, addr: Jump to location nnn + V0.
void jump_with_offset(types::Chip8& state, types::nnn instruction);
// Cxkk - RND Vx, byte: Set Vx = random byte and kk
void random(types::Chip8& state, types::xkk instruction);
// Dxyn - DRW Vx, Vy, nibble: Display n-byte sprite starting at memory
// location I at (Vx, Vy), set VF = collision.
void draw_sprite(types::Chip8& state, types::xy instruction,
                 types::n instruction_n);
// Ex9E - SKP Vx: Skip next instruction if key with the value of Vx is pressed.
void skip_if_key_pressed(types::Chip8& state, uint8_t x);
// ExA1 - SKNP Vx: Skip next instruction if key with the value of Vx is not
// pressed.
void skip_if_key_not_pressed(types::Chip8& state, uint8_t x);
// Fx07 - LD Vx, DT: Set Vx = delay timer value.
void set_register_to_delay_timer_value(types::Chip8& state, uint8_t x);
// Fx0A - LD Vx, K: Wait for a key press, store the value of the key in Vx.
void wait_for_key(types::Chip8& state, uint8_t x);
// Fx15 - LD DT, Vx: Set delau timer = Vx.
void set_delay_timer_value_to_register(types::Chip8& state, uint8_t x);
// Fx18 - LD ST, Vx: Set sound timer = Vx.
void set_sound_timer_value_to_register(types::Chip8& state, uint8_t x);
// Fx1E - ADD I, Vx: Set I = I + Vx.
void add_to_index_register(types::Chip8& state, uint8_t x);
// Fx29 - LD F, Vx: Set I = location of sprite for digit Vx
void set_sprite_location(types::Chip8& state, uint8_t x);
// Fx33 - LD B, Vx: Store BCD representation of Vx in memory locations I, I+1
// and I+2
void store_bcd(types::Chip8& state, uint8_t x);
// Fx55 - LD [I], Vx: Store registers V0 through vx in memory starting
// at location I.
void store_registers(types::Chip8& state, uint8_t x);
// Fx65 - LD Vx, [I]: Read registers V0 through Vx from memory starting at
// location I.
void load_registers(types::Chip8& state, uint8_t x);
}  // namespace instructions

#endif  // CHIP8_EMULATOR_INSTRUCTIONS_HPP
