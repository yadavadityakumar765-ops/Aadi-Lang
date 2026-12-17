# Aadi Language Support

Build aadi, then launch VS Code with `code --extensionDevelopmentPath="$PWD/vscode-extension" .` from the root. Set `aadi.compilerPath` to the absolute executable path in user settings. Open examples/hello.aadi and use **Check Aadi File** or **Run Aadi File** from the command palette. Both commands save first. The Output panel shows stdout and stderr. Diagnostics appear in Problems.

Try the fn and print snippets. For packaging, run `npx @vscode/vsce package` in this directory. The VSIX was packaged locally. Extension-host execution remains unverified. Commands are noninteractive and time out after 15 seconds.
