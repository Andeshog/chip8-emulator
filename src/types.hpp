#ifndef CHIP8_EMULATOR_TYPES_HPP
#define CHIP8_EMULATOR_TYPES_HPP

#include <array>
#include <cstdint>

static constexpr auto start_ram = 0x000;                         // 0
static constexpr auto start_state = 0x200;                       // 512
static constexpr auto start_eti600_state = 0x600;                // 1536
static constexpr auto end_ram = 0xFFF;                           // 4095
static constexpr auto ram_size = end_ram - start_ram + 1;        // 4096
static constexpr auto max_rom_size = end_ram - start_state + 1;  // 3584
static constexpr auto num_registers = 16;                        // V0 to VF
static constexpr auto stack_size = 16;                  // 16 16-bit values
static constexpr auto instruction_size = 2;             // bytes
static constexpr auto cpu_instruction_frequency = 600;  // 600 Hz
static constexpr auto delay_timer_frequency = 60;       // 60 Hz
static constexpr auto display_frequency = 60;           // 60 Hz
static constexpr auto display_width = 64;               // pixels
static constexpr auto display_height = 32;              // pixels
static constexpr auto display_size = display_width * display_height;  // pixels
static constexpr auto num_keys = 16;                                  // 0 to F
static constexpr auto fontset_start = 0x050;                          // 80
static constexpr auto font_sprites = std::array{
    0xF0, 0x90, 0x90, 0x90, 0xF0,  // 0
    0x20, 0x60, 0x20, 0x20, 0x70,  // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0,  // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0,  // 3
    0x90, 0x90, 0xF0, 0x10, 0x10,  // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0,  // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0,  // 6
    0xF0, 0x10, 0x20, 0x40, 0x40,  // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0,  // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0,  // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90,  // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0,  // B
    0xF0, 0x80, 0x80, 0x80, 0xF0,  // C
    0xE0, 0x90, 0x90, 0x90, 0xE0,  // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0,  // E
    0xF0, 0x80, 0xF0, 0x80, 0x80,  // F
};
constexpr uint32_t color_on = 0x9BBC0FFF;   // Game Boy green
constexpr uint32_t color_off = 0x0F380FFF;  // Game Boy dark green

namespace types {
struct xkk {
  uint8_t x;   // Register index (4-bit, 0 to 15)
  uint8_t kk;  // Immediate value (8-bit, 0 to 255)
};

struct nnn {
  uint16_t nnn;  // Address (12 bits, 0 to 4095)
};

struct n {
  uint8_t n;  // 4-bit value (0 to 15)
};

struct xy {
  uint8_t x;  // Register index (4-bit, 0 to 15)
  uint8_t y;  // Register index (4-bit, 0 to 15)
};

// Represents the entire state of the Chip-8 system
struct Chip8 {
  // memory
  std::array<uint8_t, ram_size> memory{};       // 4KB of memory
  std::array<uint8_t, display_size> display{};  // 64x32 monochrome display
  // registers
  std::array<uint8_t, num_registers> general_purpose_registers{};
  uint16_t index_register{};              // only 12 bits used
  uint16_t program_counter{start_state};  // starts at 0x200
  // timers
  uint8_t delay_timer{};
  uint8_t sound_timer{};
  // stack
  std::array<uint16_t, stack_size> stack{};
  uint8_t stack_pointer{};  // points to the top of the stack
  // input
  std::array<bool, num_keys> keypad{};  // state of each key (pressed or not)
  // flags
  bool draw_flag{};
  bool waiting_for_key{};
  uint8_t key_wait_register{};
};

enum class LoadError : uint8_t {
  FileNotFound,
  FileTooLarge,
  ReadError,
};

}  // namespace types

#endif  // CHIP8_EMULATOR_TYPES_HPP
