# Stack execution

VM::run gives each invocation a local operand vector, parameter map and program counter. A nested CALL invokes run recursively for compiled functions or dispatches a native operation. An implicit NIL and RETURN provide a value for void functions. The script halts at the end of its code.

Trace `aadi run examples/calculator.aadi --trace`. The stack grows to [2,3,4], multiplication leaves [2,12], addition leaves [14], and print consumes 14 and returns void. POP discards it. The VM needs no AST when running a saved program.
