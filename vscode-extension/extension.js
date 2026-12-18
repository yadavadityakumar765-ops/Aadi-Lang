const vscode = require("vscode");
const path = require("node:path");

const {format, symbols, check, builtins} = require("./language");
const {execute} = require("./compiler");

exports.activate = context => {
  const diagnostics = vscode.languages.createDiagnosticCollection("aadi");
  const output = vscode.window.createOutputChannel("Aadi");
  const completion = vscode.languages.registerCompletionItemProvider("aadi", {
    provideCompletionItems(document) {
      return symbols(document.getText()).map(entry => {
        const item = new vscode.CompletionItem(entry.label,entry.kind-1);
        item.detail = entry.detail;
        if (entry.insertText) item.insertText = new vscode.SnippetString(entry.insertText);
        return item;
      });
    }
  });
  const live = vscode.languages.createDiagnosticCollection("aadi-live");
  const pending = new Map();
  function cancel(doc) {
    clearTimeout(pending.get(doc));
    pending.delete(doc);
    live.delete(doc.uri);
  }
  function schedule(doc) {
    if (doc.languageId !== "aadi") return;
    cancel(doc);
    diagnostics.delete(doc.uri);
    const timer = setTimeout(async () => {
      try {
        const errors = await check(doc.getText());
        if (pending.get(doc) !== timer || doc.isClosed) return;
        live.set(doc.uri, errors.map(({message, range:{start,end}}) =>
          new vscode.Diagnostic(new vscode.Range(start.line,start.character,end.line,end.character), message)));
      } catch(error) { output.appendLine(error.message); }
      finally { if(pending.get(doc)===timer) pending.delete(doc); }
    },350);
    pending.set(doc,timer);
  }
  context.subscriptions.push(live,
    vscode.workspace.onDidOpenTextDocument(schedule),
    vscode.workspace.onDidChangeTextDocument(event => schedule(event.document)),
    vscode.workspace.onDidCloseTextDocument(cancel),
    {dispose(){for(const timer of pending.values()) clearTimeout(timer); pending.clear();}},
    vscode.languages.registerDocumentFormattingEditProvider("aadi", {
      provideDocumentFormattingEdits(doc,options) {
        const text=doc.getText();
        return [vscode.TextEdit.replace(new vscode.Range(doc.positionAt(0),doc.positionAt(text.length)),format(text,options))];
      }
    }));
  vscode.workspace.textDocuments.forEach(schedule);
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
      cancel(doc);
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
