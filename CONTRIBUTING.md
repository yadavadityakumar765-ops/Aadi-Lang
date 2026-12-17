# Contributing to Aadi-Lang

Build and test using README.md. Before changing syntax, update docs/GRAMMAR.md and docs/LANGUAGE_SPEC.md. Add a positive example with independent expected output and a negative case for its failure mode. Run the native suite with both Release and sanitizer builds. Use clang-format on src and include/aadi. Keep generated artifacts out of Git.

For bytecode changes update the reader, writer, verifier and disassembler together. Bump the format version on incompatible changes. Rebuild WebAssembly after C++ changes and run the browser smoke test.
