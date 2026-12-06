# orderbook

A C++20 limit order book and matching engine.

## Build and test

Linux (or WSL), GCC 13+ or Clang 16+, CMake 3.20+:

```sh
cmake -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```
