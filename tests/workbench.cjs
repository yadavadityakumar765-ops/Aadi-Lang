const {test, mock} = require("node:test");
const assert = require("node:assert/strict");
const cp = require("node:child_process");
const modulePath = require.resolve("../vscode-extension/compiler");
const file = "C:\\Documents and Files\\hello.aadi";
const source = 'fn main() -> void { print("Hello, Aadi!"); print("My first programming language!"); }';
const expected = "Hello, Aadi!\nMy first programming language!";

function withExecFile(implementation) {
  delete require.cache[modulePath];
  const stub = mock.method(cp, "execFile", implementation);
  try { return require(modulePath).execute; }
  finally { stub.mock.restore(); }
}

test("sync spawn UNKNOWN falls back with the path and reason", async () => {
  const run = withExecFile(() => {
    throw Object.assign(new Error("spawn UNKNOWN"), {syscall: "spawn", code: "UNKNOWN"});
  });
  const result = await run("run", file, source, '"C:\\My Folder\\aadi.exe"');
  assert.equal(result.stdout, expected);
  assert.ok(result.notice.includes("C:\\My Folder\\aadi.exe (UNKNOWN)"));
});

test("built-in execution and diagnostics work without launching a process", async () => {
  const run = withExecFile(() => assert.fail("unexpected native execution"));
  assert.equal((await run("run", file, source, "aadi", true)).stdout, expected);
  const error = await run("check", file, "let x:int=true;", "aadi", true);
  assert.match(error.stderr, /:1:\d+: Aadi error: .*expected int/);
});

test("program errors do not trigger another execution", async () => {
  const run = withExecFile((binary, args, options, callback) => {
    assert.equal(binary, "C:\\My Folder\\aadi.exe");
    assert.deepEqual(args, ["run", file]);
    callback(Object.assign(new Error("failed"), {code: 1}), "partial", "program error");
    return {};
  });
  const result = await run("run", file, source, '"C:\\My Folder\\aadi.exe"');
  assert.deepEqual(result, {code: 1, stdout: "partial", stderr: "program error"});
});
