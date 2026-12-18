const vscode = require("vscode");
const {execFile} = require("node:child_process");
const path = require("node:path");

const keywords = "class extends this super static private new let const fn if else while for return continue break true false int float bool string void dict json try catch throw import".split(" ");
const builtins = "print println len keys has remove push pop readFile writeFile appendFile fileExists jsonParse jsonGet jsonKind jsonStringify jsonText jsonNumber jsonBool jsonSize".split(" ");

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
      return Array.from(items, ([name, kind]) => new vscode.CompletionItem(name, kind));
    }
  });
  context.subscriptions.push(diagnostics, output, completion);
  for (const command of ["run", "check", "trace"]) {
    context.subscriptions.push(vscode.commands.registerCommand("aadi." + command, async () => {
      const doc = vscode.window.activeTextEditor?.document;
      if (!doc || doc.languageId !== "aadi" || !(await doc.save())) return;
      const binary = vscode.workspace.getConfiguration("aadi").get("compilerPath");
      const args = command === "trace" ? ["run", doc.fileName, "--trace", "--max-steps", "10000"] :
        [command, doc.fileName];
      const child = execFile(binary, args, {timeout: 15000},
        (err, stdout, stderr) => {
          output.clear();
          output.append(stdout + stderr || err?.message || "Aadi check passed");
          output.show(true);
          const grouped = new Map();
          for (const m of stderr.matchAll(/^(.+):(\d+):(\d+): Aadi error: (.*)$/gm)) {
            const file = path.resolve(m[1]);
            const p = new vscode.Position(Number(m[2])-1, Number(m[3])-1);
            if (!grouped.has(file)) grouped.set(file, []);
            grouped.get(file).push(new vscode.Diagnostic(new vscode.Range(p,p.translate(0,1)),m[4]));
          }
          diagnostics.clear();
          for (const [file, items] of grouped) diagnostics.set(vscode.Uri.file(file),items);
        });
      child.stdin?.end();
    }));
  }
};
