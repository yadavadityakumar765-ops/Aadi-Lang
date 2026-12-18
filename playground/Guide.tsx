import {marked} from "marked";
import {useEffect, useState} from "react";
import modules from "../docs/MODULES.md?raw";
import objects from "../docs/OBJECTS.md?raw";
import language from "../docs/LANGUAGE_SPEC.md?raw";
import library from "../docs/STANDARD_LIBRARY.md?raw";
import grammar from "../docs/GRAMMAR.md?raw";
import errors from "../docs/ERROR_CODES.md?raw";

const pages = {objects, modules, language, library, grammar, errors};
const titles = {objects:"Classes & dictionaries",modules:"Modules & I/O",language:"Language",library:"Library",grammar:"Grammar",errors:"Diagnostics"};
type Topic = keyof typeof pages;

export function Guide(){
  const [hash,select]=useState(location.hash);
  useEffect(()=>{
    const update=()=>select(location.hash);
    window.addEventListener("hashchange",update);
    return ()=>window.removeEventListener("hashchange",update);
  },[]);
  if(!hash.startsWith("#guide")) return null;
  const topic=hash.split("/")[1] as Topic;
  const key=Object.hasOwn(pages,topic)?topic:"objects";
  // Only bundled documentation enters the Markdown renderer.
  const html=marked.parse(pages[key].replaceAll("(GRAMMAR.md)","(#guide/grammar)"),{async:false});
  return <div className="guide">
    <nav aria-label="Documentation">
      {(Object.keys(pages) as Topic[]).map(k=>
        <a key={k} href={"#guide/"+k} aria-current={k===key?"page":undefined}>{titles[k]}</a>)}
      <a href="#editor">Back to editor</a>
    </nav>
    <div className="prose" dangerouslySetInnerHTML={{__html:html}}/>
  </div>
}
