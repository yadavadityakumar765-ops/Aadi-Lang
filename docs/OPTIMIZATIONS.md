# Optimization levels

Compiler::emit applies local rewrites during lowering. -O0 emits direct code. -O1 folds two numeric literals when the result is an integer or boolean. Failed arithmetic stays in the instruction stream. -O2 also applies the remaining rows.

| Source | Before | After |
|---|---|---|
| 2+3 | LIT 2, LIT 3, BINARY + | LIT 5 |
| const x=2 followed by reading x | LOAD x | LIT 2 |
| if(false) { print(1); } | conditional jump and call | omitted |
| return 1 followed by print | RETURN and following call | RETURN |
| i++ * 1 | update, LIT 1, BINARY * | update once |
| 42 as a statement | LIT 42, POP | omitted |

Propagation uses unique resolved keys and only literal const initializers. No multiplication by zero rewrite is allowed because it could drop a call or trap. Compare disassembly at different levels. tests/test.py checks each successful program at all three levels.
