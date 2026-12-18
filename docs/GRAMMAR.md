# Aadi grammar

```ebnf
program = {"import",stringLiteral,";"}, {class | function | statement};
class = "class", id, ["extends",id], "{", {["private"],["static"],(field | function | constructor)}, "}";
field = "let", id, ":", type, ["=",expr], ";";
constructor = "fn", "constructor", "(", [param,{",",param}], ")", ["->","void"], block;
function = "fn", id, "(", [param,{",",param}], ")", "->", type, block;
param = id, ":", type;
type = ("json"|"int"|"float"|"bool"|"string"|"void"|id|"dict","<",type,">"), {"[]"};
block = "{", {statement}, "}";
statement = "try", block, "catch", "(", id, ")", block | "throw", expr, ";" | block | "if", condition, statement, ["else",statement]
 | "while", condition, statement | "for","(",simple,";",expr,";",expr,")",statement
 | (simple | "return",[expr] | "break" | "continue"),";";
condition = "(",expr,")";
simple = ("let"|"const"),id,[":",type],"=",expr | expr;
expr = unary,{binary,unary};
unary = ("!"|"-"|"~"),unary | atom,{"[",expr,"]" | ".",id,["(",args,")"]},["++"|"--"];
dictionary = "{", [expr,":",expr,{",",expr,":",expr}], "}";
atom = literal | dictionary | "new",id,"(",args,")" | id,["(",args,")"] | "[",args,"]" | "(",expr,")";
args = [expr,{",",expr}];
```
Binary groups from lowest to highest are assignment (right associative),
||, &&, |, ^, &, == !=, < > <= >=, << >>, + -, * / %.
Other groups associate left. Operands evaluate left first with logical short circuit.
Use explicit conversions. Integer overflow traps, shifts use counts 0–63 and
discard shifted bits. Zero divisors and invalid indices trap. Strings use UTF-8
bytes. Arrays share mutable storage and compare by identity. Empty literals
need a declared element type. Constants protect bindings. Functions can call
later functions. Globals initialize in source order before implicit main.
Return types must match, allowing a subclass where its base is expected. Recursion is bounded.


Identifiers start with a letter or underscore and continue with letters, digits or underscores. Literals are decimal integers, decimal fractions, quoted strings and the words true and false. Whitespace and comments separate tokens.
