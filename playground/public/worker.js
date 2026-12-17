onmessage = async ({data: {code, command, engine, level}}) => {
  let output = [], errors = [];
  try {
    importScripts("aadi.js");
    const app = await createAadi({
      print: line => output.push(line),
      printErr: line => errors.push(line),
      stdin: () => null
    });
    app.FS.writeFile("/main.aadi", code);
    const start = performance.now();
    const status = app.callMain([command,"/main.aadi","--engine="+engine,level,
      "--json","--max-steps","1000000","--max-memory","8388608"]);
    postMessage({output:output.join("\n"),error:errors.join("\n") || (status ? "Execution failed" : ""),
      time:(performance.now()-start).toFixed(2),command});
  } catch(e) {postMessage({error:String(e),output:""});}
};
