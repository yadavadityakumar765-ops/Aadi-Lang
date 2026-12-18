const {execFile} = require("node:child_process");
const {Worker} = require("node:worker_threads");

function portable(command, source) {
  return new Promise((resolve, reject) => {
    const worker = new Worker(require.resolve("./portable-worker.js"), {
      workerData: {command, source}, execArgv: []
    });
    const timer = setTimeout(() => finish(new Error("Built-in compiler timed out.")), 15000);
    let done = false;
    function finish(error, result) {
      if (done) return;
      done = true;
      clearTimeout(timer);
      worker.terminate();
      if (error) reject(error);
      else resolve(result);
    }
    worker.once("message", result => finish(result.error && new Error(result.error), result));
    worker.once("error", finish);
    worker.once("exit", code => finish(new Error("Built-in compiler stopped with code " + code)));
  });
}

function native(binary, args) {
  return new Promise((resolve, reject) => {
    const child = execFile(binary, args, {timeout: 15000}, (error, stdout, stderr) => {
      // Only fall back when the OS could not start the process. Never rerun a
      // program that has already started, even if it exited with an error.
      if (error && String(error.syscall).startsWith("spawn")) return reject(error);
      resolve({code: error?.code || 0, stdout, stderr: stderr || error?.message || ""});
    });
    child.stdin?.end();
  });
}

exports.execute = async (command, file, source, configuredPath, builtIn = false) => {
  if (builtIn) return portable(command, source);
  const binary = configuredPath.trim().replace(/^"(.+)"$/, "$1") || "aadi";
  try {
    return await native(binary, command === "trace" ? ["run",file,"--trace","--max-steps","10000"] : [command, file]);
  } catch (error) {
    if (!String(error.syscall).startsWith("spawn")) throw error;
    const result = await portable(command, source);
    return {...result, notice: "Could not start " + binary + " (" + error.code +
      "). Used the built-in Aadi compiler. To change the path, run Aadi: Select Compiler."};
  }
};
