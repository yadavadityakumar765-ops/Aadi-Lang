const vscode = require("vscode");
const {execFile} = require("node:child_process");

exports.activate = context => {
  const diagnostics = vscode.languages.createDiagnosticCollection("aadi");
  const output = vscode.window.createOutputChannel("Aadi");
  context.subscriptions.push(diagnostics, output);
  for (const command of ["run", "check"]) {
    context.subscriptions.push(vscode.commands.registerCommand("aadi." + command, async () => {
      const doc = vscode.window.activeTextEditor?.document;
      if (!doc || doc.languageId !== "aadi" || !(await doc.save())) return;
      const binary = vscode.workspace.getConfiguration("aadi").get("compilerPath");
      const child = execFile(binary, [command, doc.fileName], {timeout: 15000},
        (err, stdout, stderr) => {
          output.clear();
          output.append(stdout + stderr || err?.message || "Aadi check passed");
          output.show(true);
          const items = [];
          for (const m of stderr.matchAll(/^.*:(\d+):(\d+): Aadi error: (.*)$/gm)) {
            const p = new vscode.Position(Number(m[1])-1, Number(m[2])-1);
            items.push(new vscode.Diagnostic(new vscode.Range(p,p.translate(0,1)),m[3]));
          }
          diagnostics.set(doc.uri,items);
        });
      child.stdin?.end();
    }));
  }
};
