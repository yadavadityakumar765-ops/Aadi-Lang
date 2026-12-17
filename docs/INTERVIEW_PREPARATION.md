# Explaining Aadi

## 30 seconds

Aadi is a small statically typed language with two independent execution paths. Its C++20 front end turns source into a checked syntax tree. An interpreter walks that tree, while a compiler translates it to portable instructions for a stack VM. Running both against the same expected output helps catch errors in lowering and execution.

## Two minutes

Start with a question. What changes when we replace direct evaluation with bytecode? Walk through `print(2+3);` and show the token stream, AST and disassembly. The type checker resolves names before either engine starts. Both engines share arithmetic, native calls and array storage, but their control flow differs. The tree interpreter visits child nodes and unwinds return signals. The compiler encodes branches as jumps. A saved file can run independently of the parser.

Next, show `examples/gc.aadi`. The array registry holds temporary allocations until the collector can classify roots and trace reachable children. The final report distinguishes one live array from 500 discarded arrays. Then show why benchmarks matter. On the measured recursive workload the VM was faster, but the difference between VM levels was small relative to the observed variability. End with limitations such as byte-oriented strings and incomplete memory accounting.

## Ten-minute live walkthrough

1. Minutes 0–2. Run tokens and ast on examples/calculator.aadi. Point to the multiplication nested under addition.
2. Minutes 2–4. Run check and explain why replacing 3 with a string would fail. Compare --engine=ast and --engine=vm.
3. Minutes 4–6. Disassemble at -O0 and -O1. Trace the stack from 2, 3 and 4 to 14. Compile to build/demo.aadiBC and execute the saved file.
4. Minutes 6–8. Switch to recursion in factorial.aadi and explain call frames. Run gc.aadi with --gc-stats.
5. Minutes 8–10. Show the differential suite, timing report, browser worker and remaining limitations.

## Technical questions

### Front end

1. **What executes first?** The driver in src/main.cpp reads a file and calls lex. Parsing and Check::run must succeed before run selects either backend.
2. **Why C++20?** Variant represents runtime values and RAII handles exceptions. Map membership checks and erase_if simplify the symbol tables and sweep pass.
3. **What is a token?** Token in parser.hpp holds spelling, kind and source coordinates. Its offset and spelling length form a half-open byte range.
4. **How does lex handle comments?** It recognizes both slash prefixes before operators. A block scan searches for the first closing delimiter and fails at EOF.
5. **Why longest match?** Reading the equals sign separately in == changes equality to assignment. lex tests two-character operators before accepting single characters.
6. **Why recursive descent?** Statement syntax is recognizable from its leading token. Parser::stmt maps each form to explicit code with localized error reporting.
7. **How does precedence work?** The groups table assigns a rank. expr passes a larger minimum to the right operand so lower-ranked operators wait for the outer call.
8. **Why is assignment right associative?** expr retains the same minimum for assignment. That lets b=c form before a receives its result.
9. **What is an AST?** Node represents the meaningful operations after punctuation is consumed. Its children record evaluation order and structural nesting.
10. **What does parsing cost?** Token consumption is generally linear. Copying value-owned subtrees can increase cost for deeply nested input, so expression nesting is bounded.

### Semantic analysis

11. **Where are symbols stored?** Check::scopes is a vector of ordered maps. Each entry points to the declaration within the original tree.
12. **How does shadowing work?** lookup checks the innermost map first. bind assigns a distinct serial key so engines need no repeated lexical search.
13. **Why index functions first?** Signatures are needed to check calls. Collecting them before bodies supports forward calls and mutual recursion.
14. **How does inference work?** A declaration without a type adopts its initializer's checked type. A void expression cannot introduce a binding.
15. **Why reject an untyped empty array?** No element can establish T. A declared int[] passes the missing evidence to the initializer.
16. **How are nested arrays checked?** element removes one suffix. Repeating that operation provides the expected type for each nested literal.
17. **Why protect const bindings separately?** Rebinding a variable changes its stored handle. Mutating the array through that handle preserves the binding and is allowed.
18. **How is return coverage checked?** Check::returns recognizes direct returns and conditionals with both branches returning. It conservatively rejects some loops that always return.
19. **How is break validated?** A loop counter increases during body checking. A break with zero enclosing loops is rejected before execution.
20. **Can a valid global be unavailable?** A function can refer to a global whose initializer has not run. Runtime::slot reports the premature read.

### Runtime

21. **What stores values?** Value in value.hpp extends variant with void, int64, double, boolean, string and array alternatives. The checker determines which alternatives an operator accepts.
22. **How does integer addition avoid undefined overflow?** binary uses compiler overflow builtins and checks the result flag. The runtime reports failure instead of using an overflowing expression.
23. **What makes division special?** Checking zero alone misses minimum integer divided by −1. Both division and remainder guard that pair.
24. **How does short circuiting work?** Tree::eval uses conditional evaluation. The compiler emits AND or OR with a jump over the right subtree.
25. **How is recursion implemented?** Each call creates a fresh local map and uses the shared globals. A depth check limits nesting before evaluating the body.
26. **What does a return do in the tree engine?** Jump carries a value through nested blocks. Loop handlers propagate returns to the function boundary.
27. **Why share native functions?** nativeType checks the call signature and native implements behavior. Both engines inherit the same bounds and conversion rules.
28. **How does array assignment avoid invalidation?** Keep the handle and index while evaluating the right side. Look up the element again after any resize.
29. **Why use byte indexing?** Indexing a string byte is constant time. A Unicode character can span multiple bytes, so a single index may yield incomplete text.
30. **How is interactive state kept?** The REPL checks accumulated declarations again and skips already executed statements. Stored globals carry values across submissions.

### Compiler and VM

31. **What is bytecode?** It is a compact instruction representation defined in code.hpp. The VM dispatches opcodes rather than feeding them to a CPU directly.
32. **What is a constant pool?** save collects unique literal spellings. Each serialized LIT uses an index so repeated literals share storage on disk.
33. **How are branches patched?** Compiler::emit records an instruction index before emitting the target block. patch fills in the final absolute destination.
34. **Where does continue jump?** In for loops it targets the update. In while loops it reaches the back edge that retests the condition.
35. **How does the operand stack work?** Expressions leave a value on a vector. Binary operations pop the right operand first and then the left.
36. **What is a call frame?** VM::run holds a local map, operand vector and program counter for each invocation. C++ recursion retains the caller's state.
37. **Why push void?** Every call has the same stack effect after consuming arguments. A statement can always discard one result.
38. **How does the verifier work?** verify propagates stack heights along reachable edges. Reaching a join with inconsistent heights indicates malformed control flow.
39. **What is still missing from validation?** Stack heights alone cannot prove runtime types. A stronger verifier would track typed abstract values and validate each operator.
40. **Why can the VM be faster?** Linear instructions reduce repeated traversal and string-based node dispatch. Native-call overhead, operand copies and program size can reverse the result.

### Memory, performance and evolution

41. **What owns an array?** The heap registry holds one strong handle. Variables and nested arrays can also hold handles to the same storage.
42. **How are roots detected?** Heap::collect counts registered incoming array edges. Extra owners indicate references from outside the heap graph.
43. **How does marking terminate?** The worklist checks a visited set before traversing each array. A repeated edge therefore cannot cause endless traversal.
44. **What does sweeping release?** Unmarked containers are cleared and registry references removed. RAII releases remaining storage when its final owner disappears.
45. **What does collection cost?** The collector scans all registered arrays and their elements. Average work is linear with hashed membership, and auxiliary storage scales with object count.
46. **How are leaks investigated?** Compare repeated allocation runs and live counts and run ASan. Passing tests only cover exercised execution paths.
47. **What does constant folding preserve?** Compiler::emit calls the checked arithmetic implementation. A failing operation remains in bytecode so its runtime error is conditional on execution.
48. **Why avoid simplifying zero times a call?** The call might mutate state or fail. Multiplying an integer by one is safer because the original expression still runs exactly once.
49. **How is performance measured?** benchmarks/run.py verifies outputs, discards a warm-up and reports medians and standard deviations. Separate compilation wall time includes process startup.
50. **How could native generation be added?** Start with a typed control-flow representation after Check. Lower operations to target instructions while preserving overflow branches, ABI conventions and GC root visibility. Keep the AST as a differential reference.

## Preparation checklist

Be able to trace lexical scope, precedence, evaluation order, stack effects, recursion, aliasing, root marking, checked arithmetic and benchmark variability without reading slides.

Resume templates to adapt only to work you personally performed

- Validated a C++20 language across 182 native test cases, including independent AST and bytecode execution.
- Compared eight workloads using one warm-up and seven measured runs per configuration and reported output-checked medians.
