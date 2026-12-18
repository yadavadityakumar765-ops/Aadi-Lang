const vscode = require("vscode");
const fs = require("node:fs");
const path = require("node:path");
const os = require("node:os");
const assert = require("node:assert/strict");

exports.run = async () => {
  const dir = fs.mkdtempSync(path.join(os.tmpdir(), "aadi-host-"));
  for (const [command, source, message] of [
    ["check", "let x:int=true;", "expected int"],
    ["check", "class X {} print(new X().bad);", "unknown field"],
    ["trace", 'throw "caught by host";', "caught by host"],
    ["run", "print(1/0);", "division by zero"]
  ]) {
    const file = path.join(dir, command + source.length + ".aadi");
    fs.writeFileSync(file, source);
    const doc = await vscode.workspace.openTextDocument(file);
    await vscode.window.showTextDocument(doc);
    assert.equal(doc.languageId, "aadi");
    await vscode.commands.executeCommand("aadi." + command);
    const found = () => vscode.languages.getDiagnostics(doc.uri)
      .some(d => d.message.includes(message));
    for (let i = 0; i < 100 && !found(); i++)
      await new Promise(resolve => setTimeout(resolve, 100));
    assert.ok(found(), command + " diagnostic missing");
  }
  const doc=vscode.window.activeTextEditor.document;
  const results=await vscode.commands.executeCommand("vscode.executeCompletionItemProvider",doc.uri,new vscode.Position(0,0));
  assert.ok(results.items.some(i=>i.label==="jsonParse"));
  const hello = path.join(dir, "hello world.aadi");
  fs.writeFileSync(hello, 'fn main() -> void { print("Hello, Aadi!"); print("My first programming language!"); }');
  await vscode.window.showTextDocument(await vscode.workspace.openTextDocument(hello));
  const result = await vscode.commands.executeCommand("aadi.runBuiltIn");
  assert.equal(result.code, 0);
  assert.equal(result.stdout, "Hello, Aadi!\nMy first programming language!");
  console.log(result.stdout);
  const config = vscode.workspace.getConfiguration("aadi");
  const previous = config.inspect("compilerPath").globalValue;
  try {
    await config.update("compilerPath", path.join(dir, "missing file.exe"), true);
    const fallback = await vscode.commands.executeCommand("aadi.run");
    assert.equal(fallback.stdout, result.stdout);
    assert.match(fallback.notice, /ENOENT/);
  } finally {
    await config.update("compilerPath", previous, true);
  }
  console.log("Aadi host tests passed");
};
