const {execute} = require("./compiler");
const keywords = "class extends this super static private new let const fn if else while for return continue break true false int float bool string void dict json try catch throw import".split(" ");
const builtins = "print println assert input clock len keys has remove push pop sort reverse upper lower trim contains split substring toInt toFloat toString toBool abs sqrt floor ceil round min max pow sin cos log exp clamp startsWith endsWith indexOf isLeapYear daysInMonth readFile writeFile appendFile fileExists jsonParse jsonGet jsonKind jsonStringify jsonText jsonNumber jsonBool jsonSize".split(" ");

// Mask literals and comments while preserving line numbers and UTF-16 offsets.
function mask(source) {
  return source.replace(/"(?:\\.|[^"\\\r\n])*(?:"|$)|\/\/[^\n]*|\/\*[\s\S]*?(?:\*\/|$)/gm,
    token => token.replace(/[^\r\n]/g," "));
}

function format(source, options = {}) {
  const lines = mask(source).split(/\r?\n/);
  const unit = options.insertSpaces === false ? "\t" : " ".repeat(Math.min(8,Math.max(1,options.tabSize || 4)));
  let depth = 0;
  return source.split(/\r?\n/).map((line,i) => {
    const code = lines[i];
    const indent = Math.max(0, depth - (code.trimStart().match(/^}+/)?.[0].length || 0));
    for (const brace of code.match(/[{}]/g) || [])
      depth = Math.max(0,depth + (brace === "{" ? 1 : -1));
    return line.trim() ? unit.repeat(Math.min(128,indent)) + line.trim() : "";
  }).join(source.includes("\r\n") ? "\r\n" : "\n");
}

function symbols(source) {
  const items = new Map();
  for (const label of keywords) items.set(label,{label,kind:14});
  for (const label of builtins) items.set(label,{label,kind:3,detail:"Aadi built-in function",insertText:label+"($0)",insertTextFormat:2});
  const text = mask(source);
  for (const [,kind,label,signature] of text.matchAll(/\b(fn|class|let|const)\s+(\w+)([^\n{=;]*)/g)) {
    items.set(label,{label,kind:kind==="fn"?3:kind==="class"?7:6,detail:(kind+" "+label+signature).trim()});
    if (kind==="fn") for (const [,name,type] of signature.matchAll(/(\w+)\s*:\s*(\w+(?:\[\])?)/g))
      items.set(name,{label:name,kind:6,detail:"parameter "+name+": "+type});
  }
  return [...items.values()];
}

async function check(source) {
  // Single-file checks never access disk or run the user's program.
  if (/^\s*import\b/m.test(mask(source))) return [];
  const {stderr} = await execute("check","main.aadi",source,"",true);
  const lines = source.split(/\r?\n/);
  return Array.from(stderr.matchAll(/^.*?:(\d+):(\d+): Aadi error: (.*)$/gm), m=>{
    const line = Math.max(0,Number(m[1])-1);
    const character = Buffer.from(lines[line] || "").subarray(0,Number(m[2])-1).toString().length;
    return {severity:1,source:"Aadi",message:m[3],range:{start:{line,character},end:{line,character:character+1}}};
  });
}
module.exports = {format,symbols,check,builtins};
