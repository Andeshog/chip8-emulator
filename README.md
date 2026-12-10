# CHIP-8 Emulator

Built in C++ with SDL3. Passes all tests in the [Timendus test suite](https://github.com/Timendus/chip8-test-suite).

![Tetris running in the emulator](docs/chip8-demo.gif)

### build
```bash 
cmake -B build && cmake --build build
```

### run
Input desired rom as argument. If no argument is given, the default rom is ran.
```bash
./build/chip8_emulator <path_to_rom>
```
