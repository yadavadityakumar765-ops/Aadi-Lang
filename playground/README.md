# Aadi Playground

Install Node 22.12+ and activate Emscripten (tested with 3.1.69). In this directory run

```sh
npm ci
npm run wasm
npm run build
npm run dev
```

The build places the real C++ CLI and WebAssembly module in public. Serve the app at the origin root or a project subdirectory with a trailing slash. Every action creates a worker with a private virtual file system. Stop terminates it. Execution has one million steps, an 8 MiB array budget and a 128 MiB WebAssembly memory ceiling. Input receives EOF. The elapsed time includes compiler work inside callMain.

Run `python3 tests/browser.py` from the project root with Playwright and Chromium installed to test the production bundle. CodeMirror uses C++ highlighting as an approximation. Programs stay in the browser.

Open **Docs** or visit **#guide/objects** for the 0.2.0 documentation site. The guide is compiled from repository Markdown. Returning to the editor preserves the current program.
