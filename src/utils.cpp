#include "utils.hpp"

#include <algorithm>
#include <cassert>
#include <fstream>
#include <print>

#include "types.hpp"

void dump_state(const types::Chip8& s) {
  const uint16_t op =
      (s.memory[s.program_counter] << 8) | s.memory[s.program_counter + 1];
  std::println(
      "PC={:04X} opcode={:04X} I={:04X} SP={:02X} V={::02X} stack={::04X}",
      s.program_counter, op, s.index_register, s.stack_pointer,
      s.general_purpose_registers, s.stack);
}

void load_fontset_into_memory(types::Chip8& state) {
  std::ranges::copy(font_sprites, state.memory.begin() + fontset_start);
}

std::expected<std::vector<uint8_t>, std::string> load_rom_from_file(
    const std::filesystem::path& filepath) {
  // open as binary and seek to end to get file size
  std::ifstream file(filepath, std::ios::binary | std::ios::ate);
  if (!file) {
    return std::unexpected("Failed to open file: " + filepath.string());
  }
  const auto file_size = file.tellg();
  assert(file_size < max_rom_size && "ROM size exceeds maximum allowed size");
  assert(file_size > 0 && "ROM file is empty");
  file.seekg(0, std::ios::beg);
  std::vector<uint8_t> data(static_cast<size_t>(file_size));
  static_assert(
      std::is_same_v<uint8_t, char> || std::is_same_v<uint8_t, unsigned char>,
      "uint8_t must be compatible with char for file reading");
  if (!file.read(reinterpret_cast<char*>(data.data()), file_size)) {
    return std::unexpected("Failed to read file: " + filepath.string());
  }
  return data;
}

void load_rom_into_memory(types::Chip8& state, std::span<const uint8_t> rom) {
  assert(rom.size() <= max_rom_size && "ROM size exceeds maximum allowed size");
  std::ranges::copy(rom, state.memory.begin() + start_state);
}
