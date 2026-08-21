cmake_minimum_required(VERSION 3.31)
project(6502sim C)

add_executable(6502sim src/main.c src/core/exec.c src/core/instruction.c)

add_compile_options(-fsanitize=address -Wall -Wextra -Wpedantic)
