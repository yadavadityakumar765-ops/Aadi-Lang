const lessons = [
  ["First words","Strings go between double quotes. The print function displays a value and adds a newline.",
   "Change the greeting so the program prints Hello, Aadi!","Keep the quotes, parentheses and final semicolon.",
   'print("Hello!");', "", "Hello, Aadi!"],
  ["Expressions","A named value begins with let. Multiplication and division bind more tightly than addition.",
   "Use width and height to print the area of this rectangle.","The multiplication operator is *.",
   "let width = 7;\nlet height = 6;\nprint(width + height);","","42"],
  ["Decisions","An if block runs when its condition is true. A function can return early to skip the rest of its body.",
   "Make magnitude return the absolute value of n. It should work for negative numbers, positive numbers and zero.",
   "Inside the function, use if (n < 0) { return -n; } before the final return.",
   "fn magnitude(n: int) -> int {\n    return n;\n}", "print(magnitude(-8), magnitude(0), magnitude(3));","8 0 3"],
  ["Loops","A while loop tests its condition before each iteration. Changing the counter moves the loop toward its stopping point.",
   "Return the sum of the integers from 1 through n. When n is zero return zero.",
   "Inside the loop add n to total before decreasing n.",
   "fn sum(n: int) -> int {\n    let total = 0;\n    while (n > 0) {\n        n--;\n    }\n    return total;\n}",
   "print(sum(0), sum(4), sum(10));","0 10 55"],
  ["Arrays","Indexes begin at zero. len returns the element count, so the last valid index is one less than the count.",
   "Return the last item in each nonempty array.","Replace the zero in the brackets with len(items) - 1.",
   "fn last(items: int[]) -> int {\n    return items[0];\n}","print(last([2]), last([3, 9]), last([4, 5, 7]));","2 9 7"],
  ["Dictionaries","A dict<int> associates each string key with an integer. has checks whether the key exists before a lookup.",
   "Return the score for name when it exists and zero otherwise.","Use has(scores, name) and return scores[name] inside the if block.",
   "fn score(scores: dict<int>, name: string) -> int {\n    return 0;\n}",
   'let s = {"Jo": 4, "Sam": 7};\nprint(score(s, "Jo"), score(s, "Sam"), score(s, "Lee"));',"4 7 0"],
  ["Objects","The this keyword names the current object. A field retains its value between calls and each object has its own copy.",
   "Make bump increase the counter by one and return its new value.","Increment this.value on a separate line before returning it.",
   "class Counter {\n    let value: int;\n    fn bump() -> int {\n        return this.value;\n    }\n}",
   "let a = new Counter();\nlet b = new Counter();\nprint(a.bump(), a.bump(), b.bump());","1 2 1"],
  ["Inheritance","An override replaces an inherited method. A call through a base parameter still selects the implementation of the actual object.",
   "Override sound in Cat so a Cat returns meow while Animal still returns quiet.",
   "Copy the sound method into Cat and change its returned string.",
   'class Animal {\n    fn sound() -> string { return "quiet"; }\n}\nclass Cat extends Animal {\n\n}',
   'fn hear(a: Animal) -> string { return a.sound(); }\nprint(hear(new Animal()), hear(new Cat()));',"quiet meow"]
];
const el = id => document.getElementById(id);
const editor = el("editor");
const drafts = lessons.map(row => row[4]);
const passed = new Set();
let active = 0, task, timer;
function update(){
  el("score").textContent = passed.size+" / "+lessons.length+" complete";
  el("progress").max = lessons.length;
  el("progress").value = passed.size;
  el("next").disabled = !passed.has(active) || active === lessons.length-1;
  document.querySelectorAll("nav button").forEach((btn,i)=>{
    btn.textContent=(passed.has(i)?"✓ ":String(i+1).padStart(2,"0")+" ")+lessons[i][0];
    btn.setAttribute("aria-current",i===active?"step":"false");
  });
}
function stop(){
  clearTimeout(timer);
  task?.terminate();
  task = null;
  el("check").disabled=false;
  el("stop").disabled=true;
}
function result(text,ok=false){
  stop();
  el("output").textContent=text;
  el("output").classList.toggle("pass",ok);
}
function openLesson(i){
  active=i;
  const [title,intro,goal,hint] = lessons[i];
  el("number").textContent="Lesson "+(i+1);
  document.querySelector("h1").textContent=title;
  el("intro").textContent=intro;
  el("task").textContent=goal;
  el("hint").textContent=hint;
  document.querySelector("details").open=false;
  editor.value=drafts[i];
  result("Expected output: "+lessons[i][6]);
  update();
}
function check(){
  result("Checking…");
  const [, , , , , test,expected]=lessons[active];
  task=new Worker("../worker.js");
  const current=task;
  el("stop").disabled=false;
  el("check").disabled=true;
  task.onmessage=({data})=>{
    if(task!==current)return;
    if(data.error)return result(data.error);
    if(data.output.trim()!==expected)
      return result("Expected: "+expected+"\nReceived: "+(data.output||"(no output)"));
    passed.add(active);
    update();
    result(data.output+"\n"+(passed.size===lessons.length?"Course complete!":"Correct!"),true);
  };
  task.onerror=()=>{if(task===current)result("Unable to start the compiler. Reload and try again.")};
  timer=setTimeout(()=>result("Time limit reached. Check your loop conditions."),12000);
  task.postMessage({command:"run",engine:"vm",level:"-O0",code:editor.value+"\n"+test});
}
lessons.forEach((_,i)=>{
  const btn=document.createElement("button");
  btn.onclick=()=>openLesson(i);
  document.querySelector("nav").append(btn);
});
editor.oninput=()=>{
  drafts[active]=editor.value;
  passed.delete(active);
  result("Expected output: "+lessons[active][6]);
  update();
};
editor.onkeydown=e=>{if((e.ctrlKey||e.metaKey)&&e.key==="Enter")check()};
el("reset").onclick=()=>{drafts[active]=lessons[active][4];passed.delete(active);openLesson(active)};
el("check").onclick=check;
el("next").onclick=()=>openLesson(active+1);
el("stop").onclick=()=>result("Stopped.");
openLesson(0);
