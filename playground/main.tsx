import {Guide} from "./Guide";
import React, {useState, useRef} from "react";
import {createRoot} from "react-dom/client";
import CodeMirror from "@uiw/react-codemirror";
import {cpp} from "@codemirror/lang-cpp";
import "./style.css";

const examples = Object.fromEntries(Object.entries(import.meta.glob("../examples/*.aadi",
  {query:"?raw", import:"default", eager:true})).map(([path, text])=>[path.split("/").pop()!,String(text)]));
type Branch = {op:string,text:string,children:Branch[]};
function Tree({node}:{node:Branch}) {
  return <details open><summary>{node.op} <b>{node.text}</b></summary>
    {node.children.map((child,i)=><Tree node={child} key={i}/>)}</details>
}

function Playground(){
  const [name,select]=useState("student.aadi");
  const [code,edit]=useState(examples[name]);
  const [engine,setEngine]=useState("vm"), [level,optimize]=useState("-O0");
  const [dark,toggle]=useState(true),[busy,setBusy]=useState(false);
  const [result,show]=useState({command:"",output:"",time:"",error:""});
  const worker=useRef<Worker|null>(null);
  function stop(){
    worker.current?.terminate();
    worker.current=null;
    setBusy(false);
  }
  function run(command:string){
    stop();
    const task=new Worker("./worker.js");
    worker.current=task;
    setBusy(true);
    task.onmessage=e=>{if(worker.current!==task)return;show(e.data);stop()};
    task.onerror=e=>{if(worker.current!==task)return;show({command,output:"",time:"",error:e.message});stop()};
    task.postMessage({code,command,engine,level});
  }
  return <main className={dark?"dark":""}>
    <header><strong><img src="./aadi-mark.svg" width="42" height="42" alt=""/> Aadi Playground</strong><small>0.3.0</small>
      <a href="./learn/">Learn</a><a href="https://github.com/yadavadityakumar765-ops/Aadi-Lang/releases/tag/v0.3.0">Install</a><a href="#guide/objects">Docs</a><button onClick={()=>toggle(!dark)}>{dark?"Light":"Dark"} theme</button></header><Guide/>
    <nav><select aria-label="Example" value={name} onChange={e=>{stop();show({command:"",output:"",error:"",time:""});select(e.target.value);edit(examples[e.target.value])}}>
      {Object.keys(examples).map(x=><option key={x}>{x}</option>)}</select>
      <a download={name} href={"data:text/plain;charset=utf-8,"+encodeURIComponent(code)}>Download ↓</a>
      <select aria-label="Engine" value={engine} onChange={e=>setEngine(e.target.value)}>
        <option value="vm">Bytecode VM</option><option value="ast">AST interpreter</option></select>
      <select aria-label="Optimization" value={level} onChange={e=>optimize(e.target.value)}>
        {["-O0","-O1","-O2"].map(x=><option key={x}>{x}</option>)}</select>
      <button disabled={!busy} onClick={stop}>Stop</button>
      <button className="run" onClick={()=>run("run")}>▶ Run</button></nav>
    <section><article><h3>{name}</h3><CodeMirror value={code} theme={dark?"dark":"light"}
      height="60vh" extensions={[cpp()]} onChange={edit}/></article>
    <article><div className="tabs">{Object.entries({run:"Console",tokens:"Tokens",ast:"AST",disassemble:"Bytecode"}).map(([id,label])=>
      <button key={id} aria-pressed={result.command===id} onClick={()=>run(id)}>{label}</button>)}</div>
      {result.error && <pre role="alert">{result.error}</pre>}
      {result.command==="ast" && result.output ? <Tree node={JSON.parse(result.output)}/> :
        <pre>{busy?"Running…":result.output || (result.command?"":"Run a program to see its output.")}</pre>}
    </article></section>
    <footer>Every great program has a beginning.<span>{result.time && result.time+" ms · "}Local WebAssembly</span></footer>
  </main>
}
createRoot(document.getElementById("root")!).render(<Playground/>);
