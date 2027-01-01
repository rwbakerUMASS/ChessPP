# ChessPP

This is my attempt at writing a Chess Engine in C++

Also planning on making the chess backend interface with a pytorch RL agent

## Build and test

Requires CMake 3.16 or newer and a C++20 compiler.

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --verbose
```
