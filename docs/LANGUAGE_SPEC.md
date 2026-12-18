# Aadi 1.0.0 language specification

Aadi uses static types, lexical scopes and mandatory initialization. A file is a script with optional named functions. Top-level statements run once in order. If defined, `fn main() -> void` runs once after the script. Calling main explicitly is an error.

```aadi
const size: int = 3;
let data: int[] = [];
for (let i = 0; i < size; i++) {
    push(data, i * i);
}
fn main() -> void {
    print(data); // [0, 1, 4]
}
```

## Values

| Type | Representation and operations |
|---|---|
| int | Signed 64-bit. Division truncates toward zero. Remainder has the dividend's sign. Arithmetic overflow traps, including minimum divided by −1. Right shift sign extends. |
| float | Double precision. No implicit promotion. Use toFloat before mixing numeric types. |
| bool | true or false. Conditions and logical operators require booleans. |
| string | Immutable byte sequence. Use UTF-8 for text. Indexing returns a one-byte string, which can split a character. |
| T[] | Homogeneous mutable array. Types nest, as in int[][]. Indexes start at zero. |
| void | Function result only. A bare return exits a void function. |

Assignments return the stored value. Postfix ++ and -- return the previous number. The left target and its indices are evaluated once before the right operand. Equality compares values of the same type, except arrays compare identity. A const array can be mutated through an alias or index. Empty literals use the expected type in declared initializers or assignment. Access outside the current length fails.

Blocks introduce bindings that hide outer declarations. Repeating a name in one scope fails. Function arguments are passed by value, including shared array handles. Functions can reference globals, but reading one before initialization traps. A non-void function needs an explicit return on every statically visible path. Loop termination is not used to prove returns. A continue in a for loop runs the update before testing the condition again. Both engines allow 128 nested function calls by default.

## Objects and dictionaries

[Classes and dictionaries](OBJECTS.md) covers construction, inherited fields, overriding and string-keyed lookup. A class type accepts instances of its subclasses. Arrays and dictionaries are invariant because they can be mutated. The checker resolves member names against the declared type. Runtime method selection uses the concrete class. Methods receive an implicit receiver named `this`.

## Syntax

Use // to end a line or /* and */ for a non-nesting block comment. String escapes support newline, tab, carriage return, double quote and backslash. Statements end in semicolons except blocks and control structures. See [the grammar](GRAMMAR.md) for binding rules.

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

## 1.x compatibility

The documented source language, standard library signatures and CLI run, check, compile and exec interfaces are the 1.x compatibility surface. Minor updates may add features. Patch updates may correct behavior that contradicts this specification. Error wording, optimization choices, debugger output and editor hints are implementation details. Version 1.0 writes bytecode v3 and reads v2 and v3. Only load trusted bytecode.

Calendar operations use the proleptic Gregorian leap rule, including century exceptions. String indexes and lengths count bytes. Floating point math functions use radians for angles and reject nonfinite results. See [standard library](STANDARD_LIBRARY.md) and [modules](MODULES.md).
