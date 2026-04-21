cmake_minimum_required(VERSION 3.30)
project(chip8_emulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL3 REQUIRED)
find_package(spdlog REQUIRED)

add_executable(${PROJECT_NAME} src/main.cpp
    src/instructions.cpp 
    src/sdl_handling.cpp 
    src/utils.cpp
    src/cpu.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE src)
target_compile_definitions(${PROJECT_NAME} PRIVATE DEFAULT_ROM_PATH="${CMAKE_SOURCE_DIR}/roms/br8kout.ch8")
target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3 spdlog::spdlog)
