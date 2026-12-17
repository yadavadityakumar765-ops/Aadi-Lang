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
