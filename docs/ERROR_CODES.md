# Reading diagnostics

Aadi exits with 0 for success and 1 for errors. Diagnostic locations use file, line and byte column. The phase code identifies the failing subsystem.

| Code | What to inspect |
|---|---|
| E0001 | CLI paths and arguments |
| E0101 | Invalid characters, escapes or unfinished comments |
| E0201 | Missing punctuation or malformed expressions |
| E0301 | Unknown names, signatures, types and control flow |
| W0301 | Statements after a direct unconditional transfer |
| E0401 | Arithmetic, bounds, assertions, budgets and stack frames |
| E0501 | Damaged or incompatible bytecode |

For `let n:int="3";`, use `toInt("3")` or remove the quotes. File parsing can report up to 20 syntax errors. Semantic checks stop at the first failure. Serialized execution lacks source snippets.
