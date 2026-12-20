<img src="playground/public/aadi-mark.svg" width="80" alt="Aadi logo">

# Aadi Programming Language

[![Build and test](https://github.com/yadavadityakumar765-ops/Aadi-Lang/actions/workflows/ci.yml/badge.svg)](https://github.com/yadavadityakumar765-ops/Aadi-Lang/actions/workflows/ci.yml)
[![GitHub release](https://img.shields.io/github/v/release/yadavadityakumar765-ops/Aadi-Lang)](https://github.com/yadavadityakumar765-ops/Aadi-Lang/releases)
[![MIT license](https://img.shields.io/badge/license-MIT-13795b)](LICENSE)

**Every great program has a beginning.**
## Aadi 1.0.0

[Windows installer (x64, unsigned)](https://github.com/yadavadityakumar765-ops/Aadi-Lang/releases/download/v1.0.0/Aadi-1-Setup-Windows-X64.exe) · [VS Code extension](https://github.com/yadavadityakumar765-ops/Aadi-Lang/releases/download/v1.0.0/aadi-workbench-1.0.0.vsix) · [All platforms](https://github.com/yadavadityakumar765-ops/Aadi-Lang/releases/tag/v1.0.0)

Install the VSIX with **Extensions: Install from VSIX**. Save a .aadi file and choose **Run Aadi File (Built-in)**. For Windows native commands, select `%LOCALAPPDATA%\Programs\Aadi-1\aadi.exe`.

[Previous 0.3.0 downloads](https://github.com/yadavadityakumar765-ops/Aadi-Lang/releases/tag/v0.3.0) · [1.0 language specification](docs/LANGUAGE_SPEC.md) · [Debugging and packages](docs/MODULES.md)

Build this branch using the CMake commands below. The Windows setup uses a separate Aadi-1 directory and Start menu shortcut. For a separate Workbench profile use `code --user-data-dir ./test-user --extensions-dir ./test-ext --install-extension ./aadi-workbench-1.0.0.vsix` and launch Code with those two directory options. A regular VSIX install upgrades the existing extension.

Use **Run Aadi File (Built-in)** for single files or **Aadi: Select Compiler** for a native build. **Format Document** adjusts indentation. For other editors run `node vscode-extension/prepare-runtime.cjs` then configure `node vscode-extension/server.js` as a stdio language server. Diagnostics check single files after edits. Use the native Check command for projects with imports. Completions use declarations and type annotations, without full scope analysis.

[Learn Aadi](https://yadavadityakumar765-ops.github.io/Aadi-Lang/learn/) · [Open Aadi Playground](https://yadavadityakumar765-ops.github.io/Aadi-Lang/) · [Releases](https://github.com/yadavadityakumar765-ops/Aadi-Lang/releases)

Aadi-Lang is an educational, statically typed language written in C++20. Version 1.0.0 lets you follow one program from source to bytecode and compare two ways of executing it. The parser, interpreter, compiler and virtual machine are handwritten.

```aadi
fn square(n: int) -> int {
    return n * n;
}
let values = [2, 3, 4];
for (let i = 0; i < len(values); i++) {
    print(square(values[i]));
}
```

This prints 4, 9 and 16 on separate lines. Try [34 examples](examples/) or read the [language specification](docs/LANGUAGE_SPEC.md).

## Using 1.0.0

Use this build for [modules, file I/O, exceptions and JSON](docs/MODULES.md), private and static members, and explicit parent calls. Use `python3 scripts/aadi-pkg.py --help` for offline package installation.

JSON uses the bundled MIT-licensed [nlohmann/json 3.12.0](include/nlohmann/LICENSE.MIT). Building the compiler requires no dependency downloads.

## Applications

Try the [reading journal and word-frequency report](apps/README.md). Both are written in Aadi and require compiler 0.3.0 or later. The journal imports a module and saves JSON lines. The report reads a text file and produces a CSV.

## New in 0.2.0

[Classes and dictionaries](docs/OBJECTS.md) introduces constructors, shared objects, single inheritance, dynamic dispatch and typed dictionaries.

```aadi
class Counter {
    let counts: dict<int>;
    fn constructor() { this.counts = {}; }
    fn record(name: string) -> void {
        if (!has(this.counts, name)) { this.counts[name] = 0; }
        this.counts[name]++;
    }
}
let counter = new Counter();
counter.record("hello");
print(counter.counts["hello"]);
```

Try `examples/student.aadi`, `examples/inheritance.aadi` or `examples/dictionary.aadi`. Open **Docs** inside the playground to read the guide without leaving the editor.

## Build

From the repository root, use CMake 3.21+, Python 3.10+ and a C++20 compiler. The native executable has no third-party runtime dependencies.

- Linux users can install `g++ cmake make python3` with their distribution's package manager.
- On macOS install the Xcode command line tools and CMake. Use a recent Apple Clang with C++20 support.
- On Windows install Visual Studio 2022 with the ClangCL toolset, CMake and Python. Append `-T ClangCL` to the first command for the Visual Studio generator. Use `build\\Release\\aadi.exe` for multi-configuration builds.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
./build/aadi run examples/hello.aadi
```

## Explore the compiler

```mermaid
flowchart LR
  A[.aadi] --> B[Tokens] --> C[AST] --> D[Type checker]
  D --> E[Tree interpreter]
  D --> F[Bytecode compiler] --> G[VM]
  F --> H[.aadiBC] --> I[Verifier] --> G
  E --> J[Native library]
  G --> J
```

Add the build directory to PATH or prefix these commands with its path.

```sh
aadi --version
aadi help
aadi repl
aadi tokens examples/factorial.aadi
aadi ast examples/factorial.aadi --json
aadi ast examples/factorial.aadi --dot
aadi check examples/factorial.aadi
aadi run examples/factorial.aadi --engine=ast
aadi run examples/factorial.aadi --engine=vm -O2 --trace
aadi compile examples/factorial.aadi -o build/factorial.aadiBC
aadi disassemble build/factorial.aadiBC
aadi exec build/factorial.aadiBC
aadi run examples/gc.aadi --gc-stats
aadi benchmark examples/fibonacci.aadi
```

The VM defaults to -O0. Choose -O1 for literal folding or -O2 for additional local rewrites. Use `--max-steps 100000`, `--max-depth 64` or `--max-memory 8388608` to bound evaluation, calls or array storage. Diagnostics are plain text and accept `--no-color`. The REPL also starts with no arguments. Enter `:help` for session commands.

## Project map

| Location | Contents |
|---|---|
| [include/aadi](include/aadi/) | Parser, checker, runtime, interpreter, compiler and VM |
| [src/main.cpp](src/main.cpp) | CLI and interactive console |
| [tests](tests/) | Native differential cases and browser smoke test |
| [benchmarks](benchmarks/) | Runner, CSV, JSON and timing chart |
| [Aadi Workbench](vscode-extension/) | VS Code grammar, snippets and compiler commands |
| [Aadi Playground](playground/) | React editor and WebAssembly worker |
| [docs](docs/) | [Architecture](docs/ARCHITECTURE.md), [library](docs/STANDARD_LIBRARY.md) and [interview guide](docs/INTERVIEW_PREPARATION.md) |

## Measurements

Run `python3 benchmarks/run.py build/aadi` after a Release build. Each configuration gets one warm-up and seven measured runs with output checks. Recursive Fibonacci at n=10 took median times of 1.841 ms on the AST, 0.159 ms on the VM at -O0 and 0.158 ms at -O2 on the tested Linux machine. These very small workloads are sensitive to scheduling. See the [full report](benchmarks/REPORT.md).

## Limits and contributions

This is an educational first release. String indexing uses bytes, the array budget excludes string storage, and bytecode validation is structural. Run trusted programs only. Priorities include stronger bytecode type verification, full memory accounting and more precise diagnostics. See [project status](PROJECT_REPORT.md), [contribution guidance](CONTRIBUTING.md) and [license](LICENSE).

### Experimental standalone executable

With Python 3 and a GNU-compatible C++20 compiler installed, run the following from the source root on Linux.

```sh
python3 scripts/standalone.py examples/hello.aadi --compiler ./build/aadi -o ./hello-app
./hello-app
```

The host executable embeds optimized bytecode and the VM. It runs without the source file or an installed Aadi compiler. This packaging experiment does not translate individual Aadi operations into native instructions. Use a new output path. File access stays disabled.
