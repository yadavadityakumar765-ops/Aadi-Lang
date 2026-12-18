const {parentPort, workerData} = require("node:worker_threads");
const createAadi = require("./runtime/aadi.js");

async function main() {
  // A fresh compiler and virtual filesystem per invocation, as in Aadi Playground.
  let remaining = 1024 * 1024;
  const stdout = [], stderr = [];
  function write(lines, text) {
    remaining -= Buffer.byteLength(text) + 1;
    if (remaining < 0) throw new Error("Aadi output exceeded 1 MiB.");
    lines.push(text);
  }
  const app = await createAadi({
    print: line => write(stdout, line),
    printErr: line => write(stderr, line),
    stdin: () => null
  });
  app.FS.writeFile("/main.aadi", workerData.source);
  const code = app.callMain([workerData.command === "trace" ? "run" : workerData.command, "/main.aadi",
    ...(workerData.command === "trace" ? ["--trace"] : []),
    "--max-steps", workerData.command === "trace" ? "10000" : "1000000", "--max-memory", "8388608"]);
  parentPort.postMessage({code, stdout: stdout.join("\n"), stderr: stderr.join("\n")});
}

main().catch(error => parentPort.postMessage({error: String(error)}));
