"""One case per distinct program or CLI behavior. Engine repetitions don't count."""
import json
import random
import subprocess
import sys
import tempfile
from pathlib import Path

exe = Path(sys.argv[1]).resolve()
examples = Path(__file__).resolve().parents[1] / 'examples'
tmp = tempfile.TemporaryDirectory()
src = Path(tmp.name) / "test.aadi"
bc = src.with_suffix(".aadiBC")
count = 0


def run(*args, bad=False, stdin=""):
    p = subprocess.run([exe, *args], input=stdin, capture_output=True,
                       text=True, timeout=10)
    assert p.returncode == int(bad), (args, src.read_text(), p.stderr)
    assert 'runtime error:' not in p.stderr and 'Sanitizer' not in p.stderr, p.stderr
    if bad:
        assert "Aadi error" in p.stderr, p.stderr
    return p


def good(code, expected):
    global count
    src.write_text(code)
    for engine in ["--engine=ast", "-O0", "-O1", "-O2"]:
        result = run("run", src, engine)
        assert result.stdout == str(expected)+"\n", (code, engine, result.stdout, expected)
    run("compile", src, "-o", bc)
    assert run("exec", bc).stdout == str(expected)+"\n", code
    count += 1


for name, answer in json.loads((examples/'expected.json').read_text()).items():
    good((examples/(name+'.aadi')).read_text(), answer)

for line in '''7/2|3
-7%3|-1
8-4-2|2
3+2*5|13
(3+2)*5|25
2.5/2.0|1.25
4==4|true
2!=3|true
1<0|false
3>=3|true
4<=2|false
"b">"a"|true
false && 1/0==0|false
true || 2%0==1|true
!false|true
~0|-1
7&3|3
8^3|11
8|3|11
1<<4|16
-4>>1|-2
"aa"+"bb"|aabb
"xyz"[1]|y
len("abc")|3
len([[1],[2]])|2
abs(-42)|42
abs(-3.5)|3.5
sqrt(16)|4
pow(2,5)|32
min(5,3)|3
max(-4,-1)|-1
floor(3.7)|3
ceil(-3.7)|-3
round(2.5)|3
lower("ABC")|abc
upper("abc")|ABC
trim("  x ")|x
substring("abc",1,2)|bc
contains("abc","d")|false
split("a:b:",":")|[a, b, ]
toInt("-19")|-19
toFloat("2.25")|2.25
toString(true)|true
toBool(0)|false
toBool("true")|true
toInt(3.5)|3
toFloat(true)|1
[1]==[1]|false
[[1,2],[3,4]][1][1]|4
clock()>0.0|true'''.splitlines():
    expr, answer = line.rsplit("|", 1)
    good("print("+expr+");", answer)

for code, expected in [
    ('let a=[2,1];sort(a);print(a);','[1, 2]'),
    ('let a=[2,1];reverse(a);print(a);','[1, 2]'),
    ('let a=[1];print(pop(a),len(a));','1 0'),
    ('let a=[1];let b=a;b[0]=4;print(a==b,a[0]);','true 4'),
    ('let a:int[][]=[[]];push(a[0],3);print(a);','[[3]]'),
    ('let x=1;print(x++,x);','1 2'),
    ('let x=8;x/=2;x%=3;print(x);','1'),
    ('let a=0;let b=1;a=b=8;print(a,b);','8 8'),
    ('let x=1;fn read()->int{return x;} {let x=2; print(read());}','1'),
    ('fn one()->int{return two()-1;}fn two()->int{return 2;}print(one());','1'),
    ('/*comment*/ println("ok"); // end','ok'),
    ('assert(true);print("a\\nb");','a\nb'),
    ('let x=0;while(x<4){x++;if(x==2){continue;}if(x==3){break;}}print(x);','3'),
    ('fn alloc(n:int)->int{let a=[n];if(n>0){alloc(n-1);}return a[0];}print(alloc(70));','70')
]:
    good(code, expected)

for code in [
    '@', '/*', '"unfinished', 'let = 1;', 'print(1+);', 'let x=1',
    'if(true){', 'let x:bad=0;', 'let x=missing;', 'let x=1;let x=2;',
    'let x:int=true;', 'print(1+"x");', 'print(1.0+1);','const x=1;x++;',
    'break;', 'continue;', 'return 1;', 'if(1){}', 'while("x"){}',
    'fn f()->int{}', 'fn f()->void{return 1;}', 'fn f()->int{return false;}',
    'fn f(x:int)->int{return x;} f(true);', 'fn f()->void{} f(2);',
    'fn main(x:int)->void{}', 'fn main()->void{} main();', 'foo(3);',
    'let a=[];', 'let a=[1,true];', 'print(1[0]);', 'print([1][true]);',
    'let s="x";s[0]="y";','push([1],false);','sort([[2]]);','len(2);',
    'let x=print(1);','1=2;', 'print(!2);','print(3.0%2.0);',
    'print(1&&2);','print(true<false);','{let x=1;}print(x);',
    'print('+'('*300+'1'+')'*300+');',
]:
    src.write_text(code)
    run('check', src, bad=True)
    count += 1

for expr in ["1/0","1.0/0.0","3%0","[1][-1]","[1][1]",'"x"[1]',
             "9223372036854775807+1","(-9223372036854775807-1)/-1",
             "9223372036854775807*2","1<<64","1>>-1",'toInt("abc")',
             'split("a","")','sqrt(-1)','toBool("abc")','pow(0,-1)']:
    src.write_text('print('+expr+');')
    for mode in ['--engine=ast','-O2']:
        run("run",src,mode,bad=True)
    count += 1

for code, options in [('assert(false);',[]),('let a:int[]=[];pop(a);',[]),
                      ('while(true){}',['--max-steps','50']),
                      ('let a=[1];',['--max-memory','1']),
                      ('fn f()->void{f();}f();',[])]:
    src.write_text(code)
    for mode in ['--engine=ast','--engine=vm']:
        run("run",src,mode,*options,bad=True)
    count += 1

rng = random.Random(42)
for op, fn in [('+',int.__add__),('-',int.__sub__),('*',int.__mul__),
               ('&',int.__and__),('^',int.__xor__),('|',int.__or__)]:
    a,b,c = rng.sample(range(1,100),3)
    good(f'print(({a} {op} {b})*{c});',fn(a,b)*c)

src.write_text("print(2+3);")
assert json.loads(run("ast",src,"--json").stdout)["children"][0]["op"]=="drop"
assert "digraph Aadi" in run("ast",src,"--dot").stdout
assert "7 +" in run("tokens",src).stdout
assert "BINARY" not in run("disassemble",src,"-O2").stdout
assert "BINARY" in run("run",src,"--trace").stderr
assert "reclaimed=500" in run("run",examples/'gc.aadi','--gc-stats').stderr
assert ">>> 12\n" in run("repl",stdin="let x=6;\nfn f()->int{\nreturn x*2;\n}\nf()\n:exit\n").stdout
good('print(daysInMonth(2000,2),daysInMonth(1900,2),isLeapYear(2024));',"29 28 true")
good('print(clamp(11,2,9),clamp(-1.0,0.0,1.0));',"9 0")
good('print(startsWith("foo","fo"),endsWith("foo","oo"),indexOf("abc","c"),indexOf("a","z"));',"true true 2 -1")
good('print(sin(0),cos(0),log(1),exp(0));',"0 1 0 1")
assert run("--version").stdout=="Aadi 1.0.0\n"
run("run",src,"--bad",bad=True)
run("run",src.parent/"absent.aadi",bad=True)
count += 10
run("compile",src,"-o",bc)
data=bc.read_bytes()
for broken in [b"bad!",data[:-1],data[:39]+b"\xff"+data[40:]]:
    bc.write_bytes(broken)
    run("exec",bc,bad=True)
    count += 1
good("const x=2; if(false){print(0);} else {print(x+0);} 42;",2)
good("fn foo()->int{return 1;print(4);} print(foo()*1);",1)
good("let a=1;print((a++)*1,a-0);","1 2")
good("let x=1.5;print(x++,x);","1.5 2.5")
good("print(-9223372036854775808);","-9223372036854775808")
src.write_text("let x=; let y=;")
assert run("check",src,bad=True).stderr.count("E0201")==2
src.write_text("print(1+2);")
assert "bin +" in run("ast",src).stdout
count+=2

# v0.2.0 object layout, dispatch, references and typed dictionaries
box = 'class Box { let x:int; fn add(n:int)->int {this.x+=n;return this.x;} }'
base = 'class A {fn value()->int{return 1;} fn read()->int{return this.value();}}'
child = 'class B extends A {fn value()->int{return 2;}}'
for program, expected in [
    (box+'let a=new Box();let b=new Box();a.x++;print(a.x,b.x,a==b);','1 0 false'),
    (box+'let a=new Box();let b=a;print(a.add(4),b.x,a==b);','4 4 true'),
    (box+'print(new Box().add(9));','9'),
    (box+'let a=[new Box()];a[0].x=5;print(a[0].x);','5'),
    (child+base+'let a:A=new B();print(a.read());','2'),
    (base+child+'class C extends B{} print(new C().value());','2'),
    (base+child+'let a:A[]=[new A(),new B()];print(a[0].value(),a[1].value());','1 2'),
    ('class Link {let next:Link;} let a=new Link();a.next=a;print(a.next==a);','true'),
    ('class Link {let next:Link;} for(let i=0;i<200;i++){let a=new Link();a.next=a;}print(200);','200'),
    ('let d:dict<int>={};d["x"]=1;print(has(d,"x"),d["x"]++);','true 1'),
    ('let d={"a":1,"a":2};print(len(d),d["a"]);','1 2'),
    ('let d={"a":1,"b":2};let e=d;remove(e,"a");print(d["b"],remove(e,"a"));','2 false'),
    ('let d:dict<dict<int>>={"a":{"b":3}};print(d["a"]["b"]);','3'),
    ('let d={"ok":[1,2]};push(d["ok"],3);print(d["ok"]);','[1, 2, 3]'),
    (box+'let d={"b":new Box()};print(d["b"].add(6));','6'),
    ('fn size(a:dict<int>)->int{return len(a);} print(size({}));','0'),
    ('let new=3;let class=4;print(new+class);','7')
]:
    good(program,expected)

for program in [
    'class A extends A{}', 'class A extends B{} class B extends A{}',
    'class B extends Missing{}', 'class A{} class A{}',
    'class A{let x:int;let x:string;}', 'class A{let x:Unknown;}',
    'class A{fn constructor()->int{return 1;}}',
    base+'class B extends A{fn value()->string{return "x";}}',
    base+'class B extends A{fn value(x:int)->int{return x;}}',
    'let x=new Nothing();', box+'let a=new Box(5);',
    box+'new Box().add(false);', box+'print(new Box().bad);',
    box+'new Box().x="bad";', box+'new Box().missing();',
    'class Bad {fn f()->void{this=new Bad();}}',
    'let d={};','let d={1:2};','let d={"a":1,"b":true};',
    'let d={"a":1};d[1]=2;', 'let d={"a":1};d["a"]=false;',
    'let d:dict<void>={};','let d={"a":1};has(d,1);',
]:
    src.write_text(program)
    run('check',src,bad=True)
    count+=1

for program in ['let d={"x":1};print(d["y"]);',
                'class Link{let next:Link;}print(new Link().next);']:
    src.write_text(program)
    for mode in ['--engine=ast','--engine=vm']:
        run('run',src,mode,bad=True)
    count+=1
assert '>>> 9\n' in run('repl',stdin=box+'\nlet b=new Box();\nb.add(9)\n:exit\n').stdout
count+=1
good('class A{fn same(other:A)->bool{return this==other;}}class B extends A{} let b=new B();print(b.same(b));','true')
good('class Box{let items:dict<int>;fn constructor(){this.items={};}} let b=new Box();b.items["a"]=5;print(b.items["a"]);','5')

# v1.0.0 modules, exceptions, JSON, visibility and local packages
for code, answer in [
    ('try {throw "a";} catch(e) {print(e);}', 'a'),
    ('try {try{throw "x";}catch(e){throw e+"y";}}catch(e){print(e);}', 'xy'),
    ('fn f()->int{throw "bad";}try{print(9+f());}catch(e){print(e);}print(3);','bad\n3'),
    ('fn f()->int{try{return 1;}catch(e){return 2;}}print(f());',1),
    ('for(let i=0;i<4;i++){try{if(i==0){continue;}if(i==2){break;}print(i);}catch(e){print(e);}}',1),
    ('fn f()->void{throw "e";}let n=0;while(n<200){try{f();}catch(e){n++;}}print(n);',200),
    ('try{readFile("x");}catch(e){print(e);}', 'file access requires --data-dir'),
    ('try{jsonParse("invalid");}catch(e){print("caught");}','caught'),
    ('print(jsonStringify({"a":[1,2]}));','{"a":[1,2]}'),
    ('print(jsonBool(jsonParse("true")),jsonKind(jsonParse("null")));','true null'),
    ('print(jsonSize(jsonParse("[1,2]")));','2'),
    ('print(jsonParse("1")==jsonParse("1.0"));','true'),
    ('try{jsonGet(jsonParse("{}"),"a");}catch(e){print("missing");}','missing'),
    ('class A{private fn secret()->int{return 9;}fn read()->int{return this.secret();}}print(new A().read());',9),
    ('class A{static let x:int=5;}class B extends A{} B.x++;print(A.x);',6),
    ('class A{static fn twice(x:int)->int{return x*2;}}print(A.twice(6));',12),
]:
    good(code,answer)

for code in [
    'throw 5;', 'try{print(1);}', 'try{}catch(e){}print(e);',
    'class A{private let x:int;}print(new A().x);',
    'class A{private fn m()->void{}}new A().m();',
    'class A{private static let n:int=1;}A.n++;',
    'class A{private let x:int;}class B extends A{fn f()->int{return this.x;}}',
    'class A{static fn m()->int{return this.x;}}',
    'class A{fn m()->void{super();}}', 'class A{static fn constructor(){}}',
    'class A{fn m()->void{}} A.m();', 'jsonGet("x","y");','writeFile(1,"x");'
]:
    src.write_text(code)
    run("check",src,bad=True)
    count+=1

base_dir=Path(tmp.name)
lib=base_dir/'numbers.aadi'
lib.write_text('fn number()->int{return 42;}')
(base_dir/'other.aadi').write_text('import "numbers.aadi";')
good('import "other.aadi";import "numbers.aadi";print(number());',42)
lib.write_text('import "other.aadi";')
assert 'circular import' in run('check',src,bad=True).stderr
count+=1
lib.write_text('let x:bool=1;')
assert 'numbers.aadi:1:' in run('check',src,bad=True).stderr
count+=1
src.write_text('import "missing.aadi";')
run('check',src,bad=True)
count+=1

src.write_text('writeFile("log.txt","x");appendFile("log.txt","y");print(fileExists("log.txt"),readFile("log.txt"));')
run('compile',src,'-o',bc)
for args in [('run',src,'--engine=ast'),('run',src),('exec',bc)]:
    assert run(*args,'--data-dir',base_dir).stdout=='true xy\n'
count+=1
for unsafe in ['../escape.txt','/outside.txt','folder/name']:
    src.write_text(f'writeFile("{unsafe}","bad");')
    assert 'plain file name' in run('run',src,'--data-dir',base_dir,bad=True).stderr
    count+=1

manager=examples.parent/'scripts/aadi-pkg.py'
def pkg(*args, bad=False):
    result=subprocess.run([sys.executable,manager,*args],cwd=base_dir,capture_output=True,text=True)
    assert result.returncode==int(bad),result.stderr
    return result.stdout

package=base_dir/'lib'
package.mkdir()
(package/'aadi.json').write_text('{"name":"math","version":"1.0.0"}')
(package/'main.aadi').write_text('fn twice(i:int)->int{return i*2;}')
good(pkg('install',package)+'print(twice(4));',8)
assert pkg('list')==pkg('verify')=='math 1.0.0\n'
count+=1
def library(name, deps, code):
    folder=base_dir/name
    folder.mkdir(exist_ok=True)
    (folder/'aadi.json').write_text(json.dumps(dict(name=name,version="1.0.0",dependencies=deps)))
    (folder/'main.aadi').write_text(code)
    return folder

lib=library('outer',{'inner':'1.0.0'},'import "../inner/main.aadi";')
library('inner',{'outer':'1.0.0'},'')
pkg('install',lib,bad=True)
library('inner',{},'fn triple(i:int)->int{return i*3;}')
good(pkg('install',lib)+'print(triple(3));',9)
pkg('verify')
demo=base_dir/'debug.aadi'
demo.write_text('let x=4;\nprint(x);\n')
debugger=subprocess.run([exe,'debug',demo],input='break 2\nc\nvars\nc\n',text=True,capture_output=True,timeout=10)
assert debugger.stdout.strip()=='4' and 'x = 4' in debugger.stderr,debugger
assert 'geometry@1.0.0' in pkg('catalog')
good(pkg('fetch','geometry@1.0.0','--offline')+'print(distance(3.0,4.0));',5)
pkg('fetch','geometry@2.0.0','--offline',bad=True)
debugger=subprocess.run([exe,'debug',demo],input='break 2\nbreak 3\nlist\nclear\nc\n',text=True,capture_output=True,timeout=10)
assert debugger.returncode==0 and 'break 2' in debugger.stderr and 'break 3' in debugger.stderr
count+=4
pkg('install',package,bad=True)
count+=1
(base_dir/'packages/math/main.aadi').write_text('print(0);')
pkg('verify',bad=True)
count+=1

# End-to-end data persistence and export with source and serialized apps.
for app in ["journal", "words"]:
    entry=examples.parent/"apps"/app/"main.aadi"
    run("compile",entry,"-O2","-o",bc)
    for mode,args in [("ast",["run",entry,"--engine=ast"]),
                      ("vm",["run",entry]),("saved",["exec",bc])]:
        folder=base_dir/(app+mode)
        folder.mkdir()
        cmd=[*args,"--data-dir",folder]
        if app=="journal":
            first=run(*cmd,stdin='add\nDune\n"Desert" world\nadd\nEmma\nNovel\nquit\n')
            assert first.stdout.count("Saved.")==2,first.stdout
            assert json.loads((folder/'journal.jsonl').read_text().splitlines()[0])["note"]=='"Desert" world'
            with (folder/'journal.jsonl').open('a') as f:
                f.write("not JSON\n")
            second=run(*cmd,stdin="find\ndesert\nquit\n")
            assert 'Dune | "Desert" world' in second.stdout and 'Matches: 1' in second.stdout,second.stdout
            assert "Skipped invalid record 3" in second.stdout
        else:
            (folder/"input.txt").write_text("One, two! One? THREE, two.")
            result=run(*cmd)
            assert "Most frequent: one 2" in result.stdout,result.stdout
            assert (folder/"counts.csv").read_text()=="word,count\none,2\nthree,1\ntwo,2\n"
    count+=1
print(count,"cases passed")
