"""Exercise framed, full-document LSP requests over a real pipe."""
import json
from pathlib import Path
from subprocess import PIPE, Popen

root = Path(__file__).resolve().parents[1]
server = Popen(["node",root/"vscode-extension/server.js"],stdin=PIPE,stdout=PIPE)
def send(method, params, ident=None):
    msg=dict(jsonrpc="2.0",method=method,params=params)
    if ident is not None:
        msg["id"]=ident
    body=json.dumps(msg,ensure_ascii=False).encode()
    server.stdin.write(f"Content-Length: {len(body)}\r\n\r\n".encode()+body)
    server.stdin.flush()

def read():
    header=server.stdout.readline()
    assert header.startswith(b"Content-Length:")
    size=int(header.split(b":")[1])
    assert server.stdout.readline()==b"\r\n"
    return json.loads(server.stdout.read(size))

try:
    send("initialize",{},1)
    assert read()["result"]["capabilities"]["textDocumentSync"]==1
    doc={"uri":"file:///demo.aadi","languageId":"aadi","version":1,"text":'// π\nlet x:int=true;'}
    send("textDocument/didOpen",dict(textDocument=doc))
    assert read()["params"]["diagnostics"][0]["range"]["start"]["line"]==1
    uri={"uri":doc["uri"],"version":2}
    send("textDocument/didChange",dict(textDocument=uri,contentChanges=[{"text":"fn main() -> void {\nprint(1);\n}"}]))
    assert read()["params"]["diagnostics"]==[]
    send("textDocument/completion",dict(textDocument=uri),2)
    assert any(item["label"]=="main" for item in read()["result"])
    send("textDocument/formatting",dict(textDocument=uri,options={"tabSize":2}),3)
    assert "\n  print" in read()["result"][0]["newText"]
    send("shutdown",{},4)
    assert read()["result"] is None
    send("exit",{})
    assert server.wait(timeout=4)==0
    print("LSP passed")
finally:
    if server.poll() is None:
        server.kill()
