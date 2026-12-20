# Aadi development history

## 0.1.0 milestone log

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
12. Built Aadi Language Support as a VSIX. Run and Check diagnostics passed in VS Code 1.108.0.
13. Built Aadi Playground and ran a Chromium smoke test against real WebAssembly.
14. Wrote guides, an interview walkthrough, CI configuration and the local project report.

## 0.1.0 release verification

Local release verification passed. The current focus is cross-platform and editor validation.
Verified VS Code diagnostics, Linux and Windows CI, and GitHub Pages deployment. Check GitHub Actions for the macOS jobs. Next add typed bytecode validation and string memory accounting. Known limitations include incomplete memory accounting and missing source snippets in serialized execution. See PROJECT_REPORT.md.

## 0.1.0 tests

182 native cases passed with zero failures in each of default, Release and sanitized Debug. The Chromium smoke test passed independently.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
cmake --preset sanitize
cmake --build build-san
ctest --test-dir build-san --output-on-failure
```

## 0.2.0 verification

- Added classes, typed fields, constructors, single inheritance, overrides and dictionary operations to both backends. New examples cover Student, inherited dispatch and dictionary mutation.
- Checked 230 cases with zero failures in the default, Release and ASan/UBSan builds. Executing a factorial bytecode file produced by 0.1.0 still prints 720.
- Built Aadi Playground with WebAssembly and a local Docs section. Chromium passed the five program examples, documentation navigation and compiler inspection checks.
- Tested both commands in VS Code 1.108.0, including a missing-field diagnostic. Packaged the 0.2.0 VSIX. Marketplace publication requires a publisher account.
- Reran the eight benchmark workloads. See benchmarks/REPORT.md.
- Next work includes explicit parent constructor calls, full dictionary memory accounting and typed bytecode verification.

Repeat with the CMake commands above. Use the browser and VS Code instructions in their respective README files.

Windows Debug failed during release verification. Reproduced the nested-expression crash with a 1 MiB process stack on Linux. Increased the Windows stack reserve to 16 MiB so the parser can report the existing nesting limit. Kept the regression test intact.

## 0.3.0 development

The v0.2.0 tag and Pages build were published from the release work. All seven CI jobs passed on b2fa8de. The Windows Debug stack reserve fix preserved the nesting stress test.

Implemented leading imports, file operations with explicit directory access, exceptions, JSON, local package installation, private and static members, parent calls, Trace and completions. Native, Release and sanitizer suites each passed 274 cases locally. Verified older v2 bytecode, browser execution and VS Code host integration. See docs/MODULES.md. The next package manager milestone is dependency resolution. The debugger currently provides execution traces without breakpoints.

## Learn Aadi and editor distribution

Released the 0.2.0 compiler, playground, documentation and VSIX. GitHub confirmed all seven release CI jobs passed. VS Code Marketplace publication is a separate manual workflow. The verified release package passed checksum validation there, but the publisher secret was missing.

The eight-lesson web course runs learner code using the playground worker. Tested the starter and a passing answer for each lesson in a mobile Chromium viewport. Repeat with python3 tests/course.py after the playground build.

## Applications and course integration

Added two Aadi applications under apps. End-to-end tests exercise journal persistence, failed record recovery, filtering and CSV export on both engines and saved bytecode. The full suite now has 276 distinct cases, all passing in default, Release and ASan/UBSan builds. The browser and eight-lesson course checks passed on the 0.3.0 development build as well as the stable site. GitHub Pages reported successful deployment of the stable course at /Aadi-Lang/learn/.


## VS Code Marketplace display name

The Marketplace flagged the original display name as too similar to other listings. Packaged Aadi Workbench 0.2.0 and installed it in an isolated VS Code profile. Compared every file inside the VSIX with the original GitHub release. Only the display name in both manifests and the headings in the README and changelog changed. The extension ID remains `aadi-lang.aadi-language-support`. Marketplace approval is pending.

Added [Aadi Workbench 0.2.0](https://github.com/yadavadityakumar765-ops/Aadi-Lang/releases/download/v0.2.0/aadi-workbench-0.2.0.vsix) to the stable release alongside the original package. Downloaded it, verified its SHA-256 checksum and installed it in VS Code. The manual publishing workflow now checks this file.

## Workbench 0.2.1 local test package

Packaged the 0.2.0 Playground WebAssembly compiler with the VS Code extension. Verified an upgrade from the released 0.2.0 VSIX in a clean Linux profile. The installed 0.2.1 extension passed VS Code host tests for native diagnostics, built-in execution of a two-line greeting, and automatic fallback from a missing compiler path. All three tests in `node --test tests/workbench.cjs` passed, including a simulated synchronous spawn UNKNOWN failure. Windows launch behavior on the affected computer remains unverified. This build has not been published to the Marketplace.

## 0.3.0 release checks

CTest passed with dependency resolution, cycle rejection and interactive breakpoint tests. Linux VS Code host tests and the three Workbench regression tests passed with the rebuilt 0.3.0 WebAssembly runtime. The Marketplace workflow verified the 0.2.1 package and reported a missing VSCE_PAT secret.

The full local suite passed 279 cases. Chromium verified both playground engines, inspection views and all eight interactive lessons. The user confirmed that Workbench 0.2.1 ran the greeting on Windows.

Verified the SHA-256 of the released 0.3.0 VSIX and updated the manual Marketplace workflow to use that release.

## 1.0.0 isolated development

Built both native and WebAssembly compilers. Local Release CTest passed 302 cases. The VS Code host, browser and all eight lessons passed. New Windows setup uses its own application ID, installation folder and shortcut. Branch packaging uploads CI artifacts only. The 0.3.0 release is unchanged.

The stdio LSP integration test passed initialization, Unicode framing, live diagnostics, completion, formatting and shutdown. All five Workbench tests passed. Verified HTTPS installation of geometry@1.0.0 and pinned registry source line endings so Windows checkouts retain the exact bytes in the integrity catalog.

Built a standalone Linux greeting using the embedded VM and verified its output. The packaged 1.0.0 VSIX passed the VS Code host suite. Windows CTest passed after the registry line-ending correction.

## Release 1.0.0

All ten jobs passed on e2a56b8 including macOS, Windows, Linux, installer and sanitizer checks. Refreshed the benchmark report. Pinned the registry to the tested source commit and the Marketplace workflow to the tested VSIX checksum.
