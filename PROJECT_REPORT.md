# Aadi Programming Language 0.2.0

Every great program has a beginning.

## What works

Aadi-Lang implements classes, single inheritance, dynamic dispatch, typed dictionaries, scripts and main, typed functions and recursion, lexical bindings, arrays, string operations, numeric and bitwise expressions, loops, native functions and a persistent REPL. A handwritten lexer and precedence parser feed a separate checker. The interpreter walks the resolved tree. The compiler lowers it to stack instructions with patched jumps, a serialized literal pool and a versioned .aadiBC format. The VM loads bytecode without source. Both engines use shared native functions and a tracing array heap.

## Verified locally

| Check | Result |
|---|---|
| Fresh Release build, GCC 14.2, CMake 4.5.1 on Linux x86-64 | Passed |
| Native suite, Release | 230 passed, 0 failed |
| Native suite, default build | Same 230 passed, 0 failed |
| Debug with AddressSanitizer and UndefinedBehaviorSanitizer | Same 230 passed, 0 failed, no sanitizer findings |
| Aadi Playground, Emscripten 3.1.69 and Node 24 | WebAssembly, TypeScript and Vite builds passed |
| Headless Chromium | 1 smoke test passed, 0 failed. Two execution engines, tokens, AST and disassembly checked |
| Aadi Language Support | JSON and JavaScript checks passed. VSIX packaged. Run and Check passed in VS Code 1.108.0 on Linux |
| clang-format 23.1.8 | Passed |

CTest registers one Python driver. Its 230 distinct cases include 31 complete examples. Backend and build repetitions do not increase the count. The browser test is separate. The GC workload reported 8 collections, 500 reclaimed arrays and one live array after final collection.

## Performance

Intel Xeon Platinum 8573C, GCC 14.2 Release, eight workloads, three configurations, one warm-up and seven measurements per configuration. Fibonacci(10) median execution was 2.105 ms in the interpreter, 0.173 ms on VM -O0 and 0.178 ms on VM -O2. Variation exceeds the difference between VM levels. [Full results](benchmarks/REPORT.md) include bytecode size, GC counts, compilation wall time and execution variability. Peak resident memory and dynamic instruction totals were not measured.

## Reproduction and demo

From the project root use the [build guide](README.md#build). This cloud session has a prebuilt executable at `build-v2release/aadi`. CMake and clang-format were staged temporarily under /tmp/aaditools. Emscripten was extracted locally from Debian packages. These temporary tools are excluded from the source archive.

```sh
cmake -S . -B build-v2release -DCMAKE_BUILD_TYPE=Release
cmake --build build-v2release
ctest --test-dir build-v2release --output-on-failure
build-v2release/aadi repl
build-v2release/aadi run examples/factorial.aadi --engine=ast
build-v2release/aadi compile examples/factorial.aadi -o build-v2release/demo.aadiBC
build-v2release/aadi disassemble build-v2release/demo.aadiBC
build-v2release/aadi exec build-v2release/demo.aadiBC
python3 benchmarks/run.py build-v2release/aadi
```

For an interview, compare the two factorial outputs (720), explain the recursive CALL instructions and finish with `build-v2release/aadi run examples/gc.aadi --gc-stats`. See the [50-question walkthrough](docs/INTERVIEW_PREPARATION.md).

For the browser run `npm ci && npm run wasm && npm run build && npm run dev` in playground with Emscripten active. See [worker details](playground/README.md). For the extension, follow [host instructions](vscode-extension/README.md) or install the local VSIX from build-v2. Regenerate the source ZIP with `python3 scripts/package.py` from a clean checkout.

## Limits and remaining work

- These checks ran on Linux. See GitHub Actions for remote build status. clang-tidy remains unverified.
- Bytecode verification checks structure and stack heights, without a full type proof. Only execute trusted files. Source offsets in bytecode need the original source for line mapping.
- The managed heap budget excludes dictionary key metadata, string payloads and process overhead. Calls still use the C++ stack. The browser adds a WebAssembly memory ceiling. No interactive browser stdin is provided.
- The REPL reparses earlier submissions. It has no persistent command history or transactional rollback. The optimizer performs local transformations only.
- The editor uses approximate C++ highlighting in the playground. The VS Code grammar is specific to Aadi. Further work includes richer recovery suggestions, stronger bytecode validation and full memory budgeting.
- The MIT license credits Aadi-Lang contributors. Repository naming applies to the source tree, build and archive.
