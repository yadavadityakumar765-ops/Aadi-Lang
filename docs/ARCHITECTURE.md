# From source to output

The driver in `src/main.cpp` owns a single command. Each header under `include/aadi` represents a phase or shared runtime layer. The CLI currently compiles as one translation unit.

```mermaid
flowchart LR
  Source --> lex --> Parser --> Check
  Check --> Tree --> Runtime
  Check --> Compiler --> Program --> VM --> Runtime
  Program --> save --> load --> verify --> VM
```

For `print(2+3);`, the parser creates a call holding a binary expression. Checking proves both arguments to addition are int. The AST path visits the children. The VM path emits two loads, addition, a native call and a discard. At -O1 the addition becomes a single literal. Both paths use the same print implementation.

## Class lowering in 0.2.0

Classes::resolve checks inheritance and flattens fields in base-first order. Classes::lower emits a factory and methods for every concrete class. The first method parameter is this, with the original declaring type. The checker replaces field names with fixed indexes and resolves method signatures before either engine executes. The storage tag selects an override at runtime.

Dictionaries use the same managed storage as arrays and objects. A sorted map translates keys to value slots. Removal compacts the slot vector and updates subsequent indexes. Lookup is logarithmic, removal is linear and keys returns sorted strings. Cyclic object links participate in the tracing collector.
