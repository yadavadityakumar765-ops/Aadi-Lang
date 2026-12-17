# Aadi 0.1.0 progress

## Milestone log

1. Added the CMake project, CTest entry point, grammar and language specification.
2. Added tokens, spans, escapes and lexical errors.
3. Added expression and statement parsing, syntax synchronization and three tree views.
4. Added lexical resolution, inference, signature and return checks.
5. Executed functions, arrays and control flow through Tree and shared native operations.
6. Checked CLI commands and persistent REPL state.
7. Added v2 bytecode, a literal pool, verification, disassembly and round trips.
8. Verified VM, AST and serialized execution against independent expected values.
9. Tested array marking, sweeping, execution budgets and sanitizer builds.
10. Compared -O0, -O1 and -O2 against the same successful cases.
11. Verified 28 examples and recorded eight benchmark workloads.
12. Built Aadi Language Support as a VSIX. Editor-host verification remains open.
13. Built Aadi Playground and ran a Chromium smoke test against real WebAssembly.
14. Wrote guides, an interview walkthrough, CI configuration and the local project report.

## Current milestone and next steps

Local release verification passed. The current focus is cross-platform and editor validation.
First load the VSIX in an extension development host, run both commands and confirm Problems locations. Then run the Windows ClangCL and macOS CI matrix. Next add typed bytecode validation and string memory accounting. Known limitations include incomplete memory accounting and missing source snippets in serialized execution. See PROJECT_REPORT.md.

## Tests

182 native cases passed with zero failures in each of default, Release and sanitized Debug. The Chromium smoke test passed independently.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
cmake --preset sanitize
cmake --build build-san
ctest --test-dir build-san --output-on-failure
```
