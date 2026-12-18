# Aadi Workbench

Open a saved `.aadi` file in a trusted folder. Press **Ctrl+Shift+P** and select **Run Aadi File (Built-in)**. Read the result in **Output → Aadi**. This runs the Aadi 0.2.0 WebAssembly compiler offline. No separate installation or compiler path is required.

**Run Aadi File** and **Check Aadi File** use the configured native compiler first. If the system cannot start that process, Workbench reports the failed path and uses the built-in compiler. Choose **Aadi: Select Compiler** to browse for an extracted executable. Select only a compiler you trust.

The built-in compiler runs a single file with no interactive input. It uses a fresh virtual filesystem, a million instruction steps, an 8 MiB managed memory budget, a 1 MiB output limit and a 15 second timeout.

## Build and test

Run `(cd playground && bash wasm.sh)` from the project root with Emscripten installed. The packaging step copies the generated files into `runtime/` automatically. For a development session run `node vscode-extension/prepare-runtime.cjs` first.

Try the fn and print snippets. For packaging, run `npx @vscode/vsce package` in this directory. The VSIX was packaged locally. Verified with VS Code 1.108.0 on Linux using an absolute compiler path. To repeat the host test, run code --extensionDevelopmentPath="$PWD/vscode-extension" --extensionTestsPath="$PWD/tests/extension.cjs" from the root with aadi installed on PATH. Commands are noninteractive and time out after 15 seconds.

## Version 0.2.0

Use a trusted workspace and the 0.2.0 compiler. Type class or dict and select a snippet. Class declarations, inheritance, this, new and dictionary types have dedicated keyword highlighting.

The extension executes the configured compiler locally. It needs no credentials for installation. The publisher ID is aadi-lang.
