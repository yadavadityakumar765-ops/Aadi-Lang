# Aadi bytecode v3

The .aadiBC format starts with ASCII AADI, little-endian u32 version 3, a counted pool of unique literal spellings and a counted function table. Strings are u32 lengths followed by bytes. Functions encode name, counted parameter keys and counted instructions. The $ function runs the script.

Each instruction has a one-byte opcode (order in code.hpp), u32 argument, u32 source byte offset, then either a u32 literal index or a string operand. The operand identifies a symbol, operator or function. Jump arguments are absolute instruction indexes. Byte offsets permit source mapping when the source is available. Source text is not embedded.

| Operations | Effect |
|---|---|
| LIT, NIL, LOAD | Push one value |
| DEFINE, POP | Consume the top value |
| UNARY, BINARY | Replace one or two operands with a result |
| SET, STORE_INDEX | Consume old and new values, plus array and index for indexed stores. Leave the expression result |
| INDEX, PEEK_INDEX | Read an element, optionally retaining the target |
| CALL, ARRAY | Consume the argument count and produce one result |
| JUMP, FALSE | Transfer unconditionally or consume a condition |
| AND, OR | Keep the short-circuit result or discard it to evaluate the right side |
| RETURN | Leave the frame with one result |

load checks version, truncation, field bounds, instruction IDs and jumps. verify follows reachable edges and checks stack heights and user function arity. This is structural validation. It does not prove type safety of arbitrary files. Execute trusted bytecode only.

## 0.2.0 additions

The encoding stays at v2. Compiler-generated calls use $new.Class for factories, $object.Class for allocation and @Class.method for virtual calls. Dynamic dispatch replaces the class prefix with the concrete receiver tag. Dictionary operations use $dict, $len, $keys, $has and $remove. PEEK_INDEX carries the update operator so simple assignment can insert a missing key. Older bytecode is readable by the new runtime. New operations require a 0.2.0 runtime.

## Exception regions

The 0.3.0 loader accepts both v2 and v3. The writer emits v3. TRY records the catch destination, binding key and current stack height. THROW consumes a string and unwinds to the innermost active region. The handler restores the call depth, trace and operand height. Control flow leaving a protected region retires its handler. The verifier checks both normal and catch edges. File permissions come from the current invocation and are never embedded in bytecode.
