const fs = require("node:fs");
const path = require("node:path");
const {execFileSync} = require("node:child_process");
const playground = path.join(__dirname, "..", "playground");
const artifacts = ["aadi.js", "aadi.wasm"];
const built = file => path.join(playground, "public", file);
if (!artifacts.every(file => fs.existsSync(built(file)))) {
  execFileSync("bash", ["wasm.sh"], {cwd: playground, stdio: "inherit"});
}
const runtime = path.join(__dirname, "runtime");
fs.mkdirSync(runtime, {recursive: true});
for (const file of artifacts) fs.copyFileSync(built(file), path.join(runtime, file));
