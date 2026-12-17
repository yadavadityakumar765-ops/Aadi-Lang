# Inspecting syntax

Node stores an operation, spelling, ordered child nodes, byte offset and optional type. A function's final child is its body. A for node stores initializer, condition, update and body in that order.

`aadi ast examples/calculator.aadi --json` emits the original tree before resolution. The default is an indented text tree with byte offsets. Use `--dot` for a directed graph. Checking later replaces variable spellings with unique keys, so the displayed tree preserves the author's names.
