# Building locally

See the [root build commands](../README.md#build). CMake presets debug, release and sanitize require CMake 3.21 or newer. Use cmake --preset sanitize followed by cmake --build build-san and ctest --test-dir build-san --output-on-failure. Use Clang or GCC for checked arithmetic builtins.
