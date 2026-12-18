const vscode = require("vscode");
const {execute} = require("./compiler");

exports.activate = context => {
  const diagnostics = vscode.languages.createDiagnosticCollection("aadi");
  const output = vscode.window.createOutputChannel("Aadi");
  context.subscriptions.push(diagnostics, output);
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
  for (const command of ["run", "check", "runBuiltIn"]) {
    context.subscriptions.push(vscode.commands.registerCommand("aadi." + command, async () => {
      const doc = vscode.window.activeTextEditor?.document;
      if (!doc || doc.languageId !== "aadi" || !(await doc.save())) return;
      const binary = vscode.workspace.getConfiguration("aadi").get("compilerPath", "aadi");
      output.clear();
      output.show(true);
      diagnostics.delete(doc.uri);
      try {
        const result = await execute(command === "check" ? "check" : "run",
          doc.fileName, doc.getText(), binary, command === "runBuiltIn");
        const {notice, code, stdout, stderr} = result;
        if (notice) output.appendLine(notice);
        if (stdout) output.append(stdout.endsWith("\n") ? stdout : stdout + "\n");
        if (stderr) output.append(stderr.endsWith("\n") ? stderr : stderr + "\n");
        if (!stdout && !stderr) output.appendLine(code ? "Aadi exited with code " + code :
          command === "check" ? "Aadi check passed" : "Aadi finished without output.");
        const items = [];
        for (const m of stderr.matchAll(/^.*:(\d+):(\d+): Aadi error: (.*)$/gm)) {
          const p = new vscode.Position(Number(m[1])-1, Number(m[2])-1);
          items.push(new vscode.Diagnostic(new vscode.Range(p,p.translate(0,1)),m[3]));
        }
        diagnostics.set(doc.uri,items);
        return result;
      } catch (error) {
        output.appendLine("Aadi could not complete the command. " + error.message);
      }
    }));
  }
};
