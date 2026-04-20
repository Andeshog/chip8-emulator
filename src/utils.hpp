#ifndef CHIP8_EMULATOR_UTILS_HPP
#define CHIP8_EMULATOR_UTILS_HPP

#include <expected>
#include <filesystem>
#include <span>
#include <string>
#include <vector>

#include "types.hpp"

void dump_state(const types::Chip8& state);
void load_fontset_into_memory(types::Chip8& state);
std::expected<std::vector<uint8_t>, std::string> load_rom_from_file(
    const std::filesystem::path& filepath);
void load_rom_into_memory(types::Chip8& state, std::span<const uint8_t> rom);

#endif  // CHIP8_EMULATOR_UTILS_HPP
