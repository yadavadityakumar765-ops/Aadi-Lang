# Aadi Language Support

Build aadi, then launch VS Code with `code --extensionDevelopmentPath="$PWD/vscode-extension" .` from the root. Set `aadi.compilerPath` to the absolute executable path in user settings. Open examples/hello.aadi and use **Check Aadi File** or **Run Aadi File** from the command palette. Both commands save first. The Output panel shows stdout and stderr. Diagnostics appear in Problems.

Try the fn and print snippets. For packaging, run `npx @vscode/vsce package` in this directory. The VSIX was packaged locally. Verified with VS Code 1.108.0 on Linux using an absolute compiler path. To repeat the host test, run code --extensionDevelopmentPath="$PWD/vscode-extension" --extensionTestsPath="$PWD/tests/extension.cjs" from the root with aadi installed on PATH. Commands are noninteractive and time out after 15 seconds.

## Version 0.2.0

Use a trusted workspace and the 0.2.0 compiler. Type class or dict and select a snippet. Class declarations, inheritance, this, new and dictionary types have dedicated keyword highlighting.

The extension executes the configured compiler locally. It needs no credentials for installation. The publisher ID aadi-lang must be verified by its owner before Marketplace publication.

## 0.3.0 development

Use a matching development compiler. Trace Aadi File runs at most 10,000 VM instructions. Completion candidates include language keywords, standard functions and names scanned from the current document. They are lexical suggestions without type inference.
