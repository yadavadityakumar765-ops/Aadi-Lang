// LSP over stdio, using full-document synchronization.
const {format,symbols,check} = require("./language");
const documents = new Map();
let stopping = false;
function send(payload) {
  const body = JSON.stringify({jsonrpc:"2.0",...payload});
  process.stdout.write("Content-Length: "+Buffer.byteLength(body)+"\r\n\r\n"+body);
}
function publish(uri,diagnostics) {
  send({method:"textDocument/publishDiagnostics",params:{uri,diagnostics}});
}
function dispatch({id,method,params={}}) {
  const doc = params.textDocument;
  const uri = doc?.uri;
  const previous = documents.get(uri);
  const text = previous?.text || "";
  switch(method) {
    case "initialize": return send({id,result:{capabilities:{textDocumentSync:1,completionProvider:{},documentFormattingProvider:true}}});
    case "shutdown": stopping=true; return send({id,result:null});
    case "exit": process.exit(stopping?0:1);
    case "textDocument/didClose":
      clearTimeout(previous?.timer);
      documents.delete(uri);
      return publish(uri,[]);
    case "textDocument/didOpen":
    case "textDocument/didChange": {
      clearTimeout(previous?.timer);
      const state = {text:params.contentChanges?.at(-1)?.text ?? doc.text};
      documents.set(uri,state);
      state.timer=setTimeout(async ()=>{
        try {
          const issues=await check(state.text);
          if(documents.get(uri)===state) publish(uri,issues);
        } catch(error) {console.error(error.message);}
      },250);
      return;
    }
    case "textDocument/completion": return send({id,result:symbols(text)});
    case "textDocument/formatting": {
      const lines=text.split(/\r?\n/);
      const range={start:{line:0,character:0},end:{line:lines.length-1,character:lines.at(-1).length}};
      return send({id,result:[{range,newText:format(text,params.options)}]});
    }
    default: if(id!==undefined) send({id,error:{code:-32601,message:"Unsupported method"}});
  }
}
let pending=Buffer.alloc(0);
process.stdin.on("data",chunk=>{
  pending=Buffer.concat([pending,chunk]);
  while(true) {
    const end=pending.indexOf("\r\n\r\n");
    if(end<0) return;
    const size=Number(pending.toString("ascii",0,end).match(/Content-Length:\s*(\d+)/i)?.[1]);
    if(!Number.isSafeInteger(size)||size>16777216) process.exit(1);
    const next=end+4+size;
    if(pending.length<next) return;
    const body=pending.toString("utf8",end+4,next);
    pending=pending.subarray(next);
    try {dispatch(JSON.parse(body));} catch {send({id:null,error:{code:-32700,message:"Invalid message"}});}
  }
});
