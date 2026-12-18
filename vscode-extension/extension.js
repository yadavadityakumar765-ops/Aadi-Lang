const vscode = require("vscode");
const path = require("node:path");

const keywords = "class extends this super static private new let const fn if else while for return continue break true false int float bool string void dict json try catch throw import".split(" ");
const builtins = "print println len keys has remove push pop readFile writeFile appendFile fileExists jsonParse jsonGet jsonKind jsonStringify jsonText jsonNumber jsonBool jsonSize".split(" ");
const {execute} = require("./compiler");

exports.activate = context => {
  const diagnostics = vscode.languages.createDiagnosticCollection("aadi");
  const output = vscode.window.createOutputChannel("Aadi");
  const kinds = vscode.CompletionItemKind;
  const completion = vscode.languages.registerCompletionItemProvider("aadi", {
    provideCompletionItems(document) {
      const items = new Map(keywords.map(k => [k, kinds.Keyword]));
      for (const f of builtins) items.set(f, kinds.Function);
      for (const [, kind, name] of document.getText().matchAll(/\b(fn|let|const|class)\s+(\w+)/g)) {
        items.set(name, kind === "fn" ? kinds.Function :
          kind === "class" ? kinds.Class : kinds.Variable);
      }
      for (const [, args] of document.getText().matchAll(/fn\s+\w+\s*\(([^)]*)\)/g))
        for (const [, param] of args.matchAll(/(\w+)\s*:/g)) items.set(param, kinds.Variable);
      return Array.from(items, ([name, kind]) => {
        const item = new vscode.CompletionItem(name, kind);
        if (builtins.includes(name)) {
          item.detail = "Aadi built-in function";
          item.insertText = new vscode.SnippetString(name + "($0)");
        }
        return item;
      });
    }
  });
  context.subscriptions.push(diagnostics, output, completion);
  context.subscriptions.push(vscode.commands.registerCommand("aadi.selectCompiler", async () => {
    const files = await vscode.window.showOpenDialog({
      title: "Select the Aadi compiler", openLabel: "Select compiler",
      canSelectMany: false, canSelectFolders: false, canSelectFiles: true,
      filters: process.platform === "win32" ? {Applications: ["exe"]} : undefined
    });
    if (!files?.length) return;
    const config = vscode.workspace.getConfiguration("aadi");
    const target = config.inspect("compilerPath").workspaceValue !== undefined ?
      vscode.ConfigurationTarget.Workspace : vscode.ConfigurationTarget.Global;
    await config.update("compilerPath", files[0].fsPath, target);
    vscode.window.showInformationMessage("Aadi compiler set to " + files[0].fsPath);
  }));
  for (const command of ["run", "check", "trace", "runBuiltIn"]) {
    context.subscriptions.push(vscode.commands.registerCommand("aadi." + command, async () => {
      const doc = vscode.window.activeTextEditor?.document;
      if (!doc || doc.languageId !== "aadi" || !(await doc.save())) return;
      const binary = vscode.workspace.getConfiguration("aadi").get("compilerPath", "aadi");
      output.clear();
      output.show(true);
      diagnostics.delete(doc.uri);
      try {
        const result = await execute(command === "runBuiltIn" ? "run" : command,
          doc.fileName, doc.getText(), binary, command === "runBuiltIn");
        const {notice, code, stdout, stderr} = result;
        if (notice) output.appendLine(notice);
        if (stdout) output.append(stdout.endsWith("\n") ? stdout : stdout + "\n");
        if (stderr) output.append(stderr.endsWith("\n") ? stderr : stderr + "\n");
        if (!stdout && !stderr) output.appendLine(code ? "Aadi exited with code " + code :
          command === "check" ? "Aadi check passed" : "Aadi finished without output.");
        const groups = new Map();
        for (const m of stderr.matchAll(/^(.+):(\d+):(\d+): Aadi error: (.*)$/gm)) {
          const p = new vscode.Position(Number(m[2])-1, Number(m[3])-1);
          const file = m[1] === "/main.aadi" ? doc.fileName : path.resolve(m[1]);
          if (!groups.has(file)) groups.set(file, []);
          const items = groups.get(file);
          const typo = m[4].match(/(?:unknown function|undefined variable) (\w+)$/);
          if (typo) {
            const word = typo[1];
            const hint = builtins.find(k => k.length === word.length && [...k].filter((c,i)=>c!==word[i]).length===1);
            if (hint) m[4] += ". Did you mean " + hint + "?";
          }
          items.push(new vscode.Diagnostic(new vscode.Range(p,p.translate(0,1)),m[4]));
        }
        diagnostics.clear();
        for (const [file, items] of groups) diagnostics.set(vscode.Uri.file(file),items);
        return result;
      } catch (error) {
        output.appendLine("Aadi could not complete the command. " + error.message);
      }
    }));
  }
};
