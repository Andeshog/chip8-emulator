#include "utils.hpp"

#include <print>

void dump_state(const types::Chip8& s) {
  const uint16_t op =
      (s.memory[s.program_counter] << 8) | s.memory[s.program_counter + 1];
  std::println(
      "PC={:04X} opcode={:04X} I={:04X} SP={:02X} V={::02X} stack={::04X}",
      s.program_counter, op, s.index_register, s.stack_pointer,
      s.general_purpose_registers, s.stack);
}
