# Aadi grammar

```ebnf
program = {function | statement};
function = "fn", id, "(", [param,{",",param}], ")", "->", type, block;
param = id, ":", type;
type = ("int"|"float"|"bool"|"string"|"void"), {"[]"};
block = "{", {statement}, "}";
statement = block | "if", condition, statement, ["else",statement]
 | "while", condition, statement | "for","(",simple,";",expr,";",expr,")",statement
 | (simple | "return",[expr] | "break" | "continue"),";";
condition = "(",expr,")";
simple = ("let"|"const"),id,[":",type],"=",expr | expr;
expr = unary,{binary,unary};
unary = ("!"|"-"|"~"),unary | atom,{"[",expr,"]"},["++"|"--"];
atom = literal | id,["(",args,")"] | "[",args,"]" | "(",expr,")";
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
Return values must match exactly. Recursion is bounded.


Identifiers start with a letter or underscore and continue with letters, digits or underscores. Literals are decimal integers, decimal fractions, quoted strings and the words true and false. Whitespace and comments separate tokens.
