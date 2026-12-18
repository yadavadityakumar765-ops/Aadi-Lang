# Aadi Programming Language

Every great program has a beginning.

Aadi-Lang · 0.3.0 development · `aadi` · `.aadi` · `.aadiBC` · `include/aadi/` · namespace `aadi`

The VS Code extension **Aadi Language Support** uses the Marketplace display name **Aadi Workbench**. The web editor is **Aadi Playground**.

## Original requirements with project naming applied

You are a senior compiler engineer, programming language designer,
C++ systems engineer and software architect.

Your responsibility is to independently design, implement, test,
debug, document and complete a production-quality educational
programming language project from scratch.

PROJECT NAME: Aadi Programming Language
LANGUAGE EXTENSION: .aadi
IMPLEMENTATION LANGUAGE: C++20

PROJECT OBJECTIVE

Build a complete, original, statically typed programming language
called Aadi from scratch.

This project is intended to be a high-quality computer science
portfolio project for software engineering internships and
placements.

The project must demonstrate:

- Compiler design
- Data structures and algorithms
- Object-oriented programming
- Memory management
- Operating system concepts
- Software architecture
- Runtime systems
- Performance optimization
- Testing and debugging
- Professional software engineering practices

============================================================
1. AUTONOMOUS DEVELOPMENT INSTRUCTIONS
============================================================

You are responsible for implementing this project independently.

Do not simply explain how to build the project.

Actually create all necessary directories, files, source code,
configuration files, documentation, tests and scripts.

Inspect the existing workspace before making changes.

If the workspace is empty, initialize the complete project.

If implementation already exists, inspect it and continue
development without unnecessarily replacing working code.

You must:

1. Analyze the requirements.
2. Create a detailed implementation roadmap.
3. Create the complete directory structure.
4. Implement every required component.
5. Install or configure required project-local dependencies
   when permitted.
6. Compile the project.
7. Run automated tests.
8. Identify and fix compilation errors.
9. Identify and fix runtime errors.
10. Test edge cases.
11. Perform integration testing.
12. Write professional documentation.
13. Implement the developer tools.
14. Verify the final project from a clean build.
15. Provide exact execution instructions.

Do not ask me to manually create individual files.

Do not stop after generating boilerplate.
Do not stop after completing the planning phase.
Do not stop after implementing only the lexer or parser.
Do not leave required features as empty functions.
Do not use fake implementations or hardcoded program outputs.
Do not claim a feature works unless it has been verified.

Make reasonable technical decisions independently.

Ask for my intervention only when genuinely blocked by missing
permissions, unavailable dependencies, external credentials or
a decision that cannot reasonably be inferred.

Do not perform destructive system changes, publish repositories,
use paid services or modify unrelated files without authorization.

Continue implementing successive milestones autonomously as long
as the environment and available execution budget permit.

Create and maintain the following files:

- AGENTS.md
- PROJECT_PLAN.md
- PROGRESS.md
- DECISIONS.md
- CHANGELOG.md

PROGRESS.md must contain:

- Completed milestones
- Current milestone
- Remaining tasks
- Known bugs
- Test status
- Exact next implementation steps
- Build and test commands

Update it after every milestone.

If execution is interrupted, the project should be resumable
from these files without requiring me to explain it again.

============================================================
2. TECHNOLOGY STACK
============================================================

Use:

- C++20
- CMake
- CTest
- GoogleTest or Catch2 when available
- Standard Template Library
- Git
- GitHub Actions
- AddressSanitizer
- UndefinedBehaviorSanitizer
- clang-format
- clang-tidy where available
- Python for supporting scripts and benchmarks
- TypeScript and React for the optional web playground
- WebAssembly using Emscripten for browser execution

The main compiler, interpreter and virtual machine must be
implemented in C++.

Do not use:

- LLVM as a replacement for the core implementation
- ANTLR
- Flex
- Bison
- Existing interpreter engines
- Existing programming language runtimes to execute Aadi
- External parser generators

Implement the lexer, parser, AST, semantic analyzer, type checker,
bytecode compiler and virtual machine yourself.

LLVM may be explored later as a separate optional backend only
after all required components are functional.

Support Linux, Windows and macOS wherever practical.

Prioritize Windows compatibility with VS Code, MSVC and MinGW,
as well as Linux with GCC and Clang.

Do not make the core build depend on internet access.
Provide a dependency-free test fallback if necessary.

============================================================
3. PROJECT STRUCTURE
============================================================

Create a clean, modular directory structure similar to:

Aadi-Lang/
│
├── CMakeLists.txt
├── CMakePresets.json
├── README.md
├── LICENSE
├── AGENTS.md
├── PROJECT_PLAN.md
├── PROGRESS.md
├── DECISIONS.md
├── CHANGELOG.md
├── CONTRIBUTING.md
├── .gitignore
├── .clang-format
├── .clang-tidy
│
├── include/aadi/
│   ├── lexer/
│   ├── parser/
│   ├── ast/
│   ├── semantic/
│   ├── types/
│   ├── interpreter/
│   ├── compiler/
│   ├── bytecode/
│   ├── vm/
│   ├── memory/
│   ├── optimizer/
│   ├── diagnostics/
│   ├── stdlib/
│   └── common/
│
├── src/
│   ├── main.cpp
│   ├── lexer/
│   ├── parser/
│   ├── ast/
│   ├── semantic/
│   ├── types/
│   ├── interpreter/
│   ├── compiler/
│   ├── bytecode/
│   ├── vm/
│   ├── memory/
│   ├── optimizer/
│   ├── diagnostics/
│   ├── stdlib/
│   └── common/
│
├── tests/
│   ├── unit/
│   ├── integration/
│   ├── regression/
│   ├── differential/
│   ├── invalid_programs/
│   └── fixtures/
│
├── examples/
├── benchmarks/
├── docs/
├── scripts/
├── playground/
├── vscode-extension/
└── .github/workflows/

Adapt this structure when technically justified.

Keep components modular and avoid unnecessarily large files.

============================================================
4. LANGUAGE SPECIFICATION
============================================================

Before implementing the parser, write a complete language
specification in docs/LANGUAGE_SPEC.md.

Document grammar using EBNF.

Aadi should support the following syntax and features.

VARIABLES

let age: int = 20;
let name: string = "Aadi";
let price: float = 99.5;
let active: bool = true;

TYPE INFERENCE

let x = 10;
let message = "Hello";

CONSTANTS

const PI: float = 3.14159;

SUPPORTED DATA TYPES

- int
- float
- bool
- string
- void
- homogeneous arrays
- nested arrays

Use signed 64-bit integers and double-precision floating point.

Define integer overflow behavior explicitly and implement it
without relying on C++ undefined behavior.

OPERATORS

Arithmetic:
+ - * / %

Comparison:
== != < > <= >=

Logical:
&& || !

Assignment:
= += -= *= /= %=

Increment and decrement:
++ --

Bitwise:
& | ^ ~ << >>

Define precedence, associativity, conversions and evaluation
order clearly.

Support short-circuit evaluation.

CONDITIONALS

if (x > 10) {
    print("Greater");
} else if (x == 10) {
    print("Equal");
} else {
    print("Smaller");
}

LOOPS

for (let i = 0; i < 10; i++) {
    print(i);
}

while (x > 0) {
    x--;
}

Support break and continue.

FUNCTIONS

fn add(a: int, b: int) -> int {
    return a + b;
}

RECURSION

fn factorial(n: int) -> int {
    if (n <= 1) {
        return 1;
    }

    return n * factorial(n - 1);
}

ARRAYS

let numbers: int[] = [10, 20, 30, 40];

print(numbers[0]);

numbers[1] = 100;

push(numbers, 50);

print(len(numbers));

STRINGS

let first = "Hello";
let second = "World";

print(first + " " + second);

COMMENTS

// Single-line comment

/* Multi-line comment */

SCOPES

Implement:

- Global scope
- Function scope
- Block scope
- Lexical scoping
- Variable shadowing in nested scopes
- Constant reassignment prevention

ENTRY POINT

Support:

fn main() -> void {
    print("Hello, Aadi!");
}

Allow simple top-level scripts when main is absent.

Specify how top-level declarations interact with main.
Do not execute main twice.

Clearly define and document:

- Numeric conversions
- Array aliasing and mutation
- Empty array type inference
- String indexing and encoding
- Function declaration order
- Return statements
- Equality semantics
- Array bounds checking
- Division by zero
- Invalid array access
- Stack overflow
- Operator precedence
- Variable initialization

Use predictable and consistent semantics across both execution
engines.

============================================================
5. LEXICAL ANALYZER
============================================================

Implement a handwritten lexer.

Required functionality:

- Token enumeration
- Token representation
- Identifier recognition
- Keyword recognition
- Integer literals
- Floating-point literals
- String literals
- Escape sequences
- Boolean literals
- Arithmetic operators
- Comparison operators
- Logical operators
- Bitwise operators
- Delimiters
- Comments
- Whitespace handling
- End-of-file token
- Invalid character detection

Track source file, line, column and source span for each token.

Provide a CLI command:

aadi tokens example.aadi

Display readable token information.

Test all token categories and malformed input.

============================================================
6. PARSER
============================================================

Implement a handwritten recursive descent parser.

Use Pratt parsing or precedence climbing for expressions.

Support:

- Expressions
- Statements
- Variable declarations
- Constant declarations
- Function declarations
- Function calls
- Nested expressions
- Unary expressions
- Binary expressions
- Assignment expressions
- Conditional statements
- Loops
- Return statements
- Break and continue
- Array literals
- Array indexing
- Block statements

Implement syntax error recovery using synchronization points.

Report multiple independent syntax errors when possible.

Prevent infinite parsing loops on malformed input.

============================================================
7. ABSTRACT SYNTAX TREE
============================================================

Design an extensible AST representation.

Use modern C++ ownership practices.

Prefer std::unique_ptr for owned AST nodes.

Include appropriate AST nodes for all supported language
constructs.

Implement:

- AST traversal
- Visitor pattern or an equivalent clean design
- AST pretty printer
- Source location tracking
- JSON AST export
- Graphviz DOT export

CLI commands:

aadi ast example.aadi

aadi ast example.aadi --json

aadi ast example.aadi --dot

The AST must represent the actual parsed source.

============================================================
8. SEMANTIC ANALYSIS AND TYPE CHECKING
============================================================

Implement a separate semantic analysis phase.

Create symbol tables using appropriate data structures.

Support:

- Variable declaration validation
- Identifier resolution
- Scope resolution
- Function signature validation
- Static type checking
- Function argument validation
- Return type validation
- Type inference
- Duplicate declaration detection
- Undefined variable detection
- Constant assignment detection
- Array element type validation
- Invalid break and continue detection
- Missing return detection
- Invalid operation detection
- Forward function declarations
- Recursive functions

Resolve identifiers to stable symbol identities or slots so
shadowed variables behave consistently in both backends.

Ensure invalid programs are rejected before execution.

Provide:

aadi check example.aadi

============================================================
9. ERROR DIAGNOSTICS
============================================================

Implement professional compiler-style diagnostics.

Every meaningful diagnostic should provide:

- Error category
- Error code
- File name
- Line number
- Column number
- Source code snippet
- Caret highlighting
- Useful explanation
- Suggested correction when possible

Example:

error[E0301]: incompatible assignment
 --> main.aadi:3:14
  |
3 | let x: int = "hello";
  |              ^^^^^^^
  |
  = expected int, found string

Support:

- Lexer errors
- Parser errors
- Semantic errors
- Type errors
- Runtime errors
- Bytecode validation errors
- Runtime stack traces
- Warnings for unreachable code

Include a --no-color option.

Never expose raw C++ exceptions as normal Aadi diagnostics.

============================================================
10. TREE-WALK INTERPRETER
============================================================

Implement a complete AST-based interpreter.

Create:

- Runtime value representation
- Environments
- Function call frames
- Scope handling
- Expression evaluation
- Statement execution
- Control flow handling
- Function execution
- Recursion support
- Array management
- String operations
- Built-in functions

Ensure the interpreter respects the language specification.

Support:

aadi run example.aadi --engine=ast

Provide configurable execution limits for recursion depth,
instruction or evaluation count, and memory usage.

============================================================
11. BYTECODE COMPILER
============================================================

Implement a custom bytecode compiler.

Translate the validated AST into bytecode instructions.

Design and document an instruction set.

Include instructions equivalent to:

- CONSTANT
- PUSH_TRUE
- PUSH_FALSE
- POP
- DUP
- ADD
- SUBTRACT
- MULTIPLY
- DIVIDE
- MODULO
- NEGATE
- NOT
- EQUAL
- GREATER
- LESS
- BIT_AND
- BIT_OR
- BIT_XOR
- SHIFT_LEFT
- SHIFT_RIGHT
- LOAD_LOCAL
- STORE_LOCAL
- LOAD_GLOBAL
- STORE_GLOBAL
- JUMP
- JUMP_IF_FALSE
- LOOP
- CALL
- RETURN
- BUILD_ARRAY
- GET_INDEX
- SET_INDEX
- CALL_NATIVE
- HALT

Add other instructions as necessary to correctly implement
every specified feature.

Implement:

- Constant pool
- Instruction encoding
- Jump patching
- Local variable slots
- Function metadata
- Source line mapping
- Loop control flow
- Bytecode serialization
- Bytecode deserialization
- Bytecode validation
- Bytecode versioning
- Bytecode disassembler

Use .aadiBC as the compiled bytecode file extension.

Commands:

aadi compile example.aadi -o example.aadiBC

aadi exec example.aadiBC

aadi disassemble example.aadiBC

Document the bytecode format in docs/BYTECODE.md.

Validate instruction boundaries, jump targets, operand types,
pool indices, stack effects and resource limits before executing
loaded bytecode.

Never serialize raw pointers or platform-dependent C++ objects.

============================================================
12. STACK-BASED VIRTUAL MACHINE
============================================================

Implement a custom stack-based virtual machine in C++.

The VM must execute generated bytecode directly.

It must not delegate execution back to the AST interpreter.

Implement:

- Operand stack
- Instruction pointer
- Call stack
- Call frames
- Local variables
- Global variables
- Arithmetic execution
- Comparison execution
- Logical operations
- Conditional branching
- Function calls
- Return values
- Recursive function execution
- Array operations
- Runtime type safety
- Stack overflow detection
- Stack underflow detection
- Runtime error reporting
- Source-level stack traces

Support configurable instruction limits.

Provide execution tracing.

Commands:

aadi run example.aadi --engine=vm

aadi run example.aadi --trace

The default execution engine should be the virtual machine
once it is fully functional.

Both execution engines must produce equivalent observable
results for valid programs and consistent errors for invalid
runtime operations.

============================================================
13. MEMORY MANAGEMENT AND GARBAGE COLLECTION
============================================================

Use RAII for compiler and interpreter infrastructure.

Implement a custom mark-and-sweep garbage collector for
VM-managed heap objects.

Support managed objects such as:

- Strings
- Arrays
- Other dynamically allocated runtime objects

Implement:

- Heap object tracking
- Allocation accounting
- Root set identification
- Mark phase
- Sweep phase
- Collection thresholds
- Object reclamation
- Memory usage statistics
- Configurable heap limits

Ensure all live objects are rooted correctly, including
temporary values during allocation and native calls.

Create stress tests that trigger collection frequently.

Provide:

aadi run example.aadi --gc-stats

Document the garbage collector design, ownership model and
limitations in docs/MEMORY_MANAGEMENT.md.

Run memory safety checks where supported.

Do not claim garbage collection is implemented if the VM
only uses shared pointers.

============================================================
14. COMPILER OPTIMIZATIONS
============================================================

Implement a configurable optimization pipeline.

Include:

- Constant folding
- Constant propagation where provably safe
- Dead code elimination
- Unreachable code elimination
- Constant condition simplification
- Safe algebraic simplification
- Bytecode peephole optimization

Provide optimization levels:

-O0
-O1
-O2

Preserve all observable program behavior.

Avoid transformations that remove side effects, change error
behavior or alter floating-point semantics incorrectly.

For every optimization, provide correctness tests and
before-and-after bytecode examples.

Support:

aadi run example.aadi -O0

aadi run example.aadi -O2

aadi disassemble example.aadi -O2

============================================================
15. STANDARD LIBRARY
============================================================

Implement a native standard library.

INPUT AND OUTPUT

- print()
- println()
- input()

Make print() produce a newline so the supplied example
programs behave consistently.

MATHEMATICS

- abs()
- sqrt()
- pow()
- min()
- max()
- floor()
- ceil()
- round()

STRINGS

- len()
- upper()
- lower()
- substring()
- contains()
- split()
- trim()

ARRAYS

- push()
- pop()
- len()
- reverse()
- sort()

TYPE CONVERSIONS

- toInt()
- toFloat()
- toString()
- toBool()

UTILITY

- assert()
- clock()

Document signatures, supported types, mutation behavior,
return types and failure conditions.

Implement shared native-function definitions to avoid
inconsistent behavior between execution engines.

Do not add unrestricted shell execution or networking to
the language.

============================================================
16. INTERACTIVE REPL
============================================================

Implement an interactive Read-Eval-Print Loop.

Starting Aadi without arguments or running aadi repl
should open the interactive console.

Example:

Aadi Programming Language

>>> let x = 10;
>>> let y = 20;
>>> x + y
30

>>> fn square(n: int) -> int {
...     return n * n;
... }

>>> square(5)
25

Support:

- Persistent variables
- Persistent function definitions
- Multi-line input
- Expression evaluation
- Error recovery
- Command history where supported
- Graceful exit
- Runtime state reset

Implement commands:

:help
:exit
:clear
:reset
:variables
:functions
:tokens
:ast
:bytecode
:engine

An invalid REPL submission must not erase previously
working definitions or corrupt the session.

============================================================
17. COMMAND-LINE INTERFACE
============================================================

Build a professional CLI.

Support:

aadi
aadi help
aadi --help
aadi --version
aadi repl
aadi run <file>
aadi check <file>
aadi tokens <file>
aadi ast <file>
aadi compile <file> -o <output>
aadi exec <bytecode>
aadi disassemble <file>
aadi benchmark <file>

CLI options:

--engine=ast
--engine=vm
--trace
--gc-stats
--no-color
--json
--dot
--max-steps
--max-memory
-O0
-O1
-O2

Provide meaningful exit codes.

Handle missing files, invalid arguments and malformed
bytecode gracefully.

============================================================
18. EXAMPLE PROGRAMS
============================================================

Create at least 25 working Aadi example programs.

Include:

1. Hello World
2. Arithmetic calculator
3. Fibonacci using recursion
4. Fibonacci using iteration
5. Factorial
6. Prime number checking
7. Sieve of Eratosthenes
8. Binary search
9. Linear search
10. Bubble sort
11. Insertion sort
12. Merge sort
13. Quick sort
14. Greatest common divisor
15. Least common multiple
16. Matrix addition
17. Matrix multiplication
18. String reversal
19. Palindrome checking
20. Two sum
21. Prefix sum
22. Maximum subarray sum
23. Binary exponentiation
24. Tower of Hanoi
25. Array frequency counting

Add further examples demonstrating:

- Nested scopes
- Functions
- Array mutation
- Standard library usage
- Garbage collection
- Optimization behavior
- Error diagnostics

Every example must actually compile and execute successfully
using the implemented language.

Provide expected outputs and automated verification.

Keep intentionally invalid examples in a separate directory.

============================================================
19. AUTOMATED TESTING
============================================================

Build a comprehensive automated testing framework.

Include:

- Lexer unit tests
- Parser unit tests
- AST tests
- Type checker tests
- Symbol table tests
- Interpreter tests
- Bytecode compiler tests
- Virtual machine tests
- Garbage collector tests
- Optimization tests
- CLI integration tests
- REPL tests
- Standard library tests
- Bytecode round-trip tests
- Invalid program tests
- Regression tests

Target at least 150 meaningful test cases.

Do not inflate test counts by duplicating equivalent tests.

Implement differential testing between:

1. AST interpreter
2. Unoptimized virtual machine
3. Optimized virtual machine

Compare outputs, return behavior and relevant diagnostics.

Include edge cases:

- Empty source files
- Invalid tokens
- Unterminated strings
- Malformed expressions
- Deeply nested expressions
- Undefined variables
- Duplicate declarations
- Type mismatches
- Division by zero
- Invalid indexing
- Negative indices
- Integer overflow
- Recursion depth limits
- Infinite loops with configured step limits
- Invalid function arguments
- Garbage collection during nested calls
- Truncated bytecode
- Invalid bytecode instructions

Use deterministic randomized expression tests with a fixed
seed where useful.

Run all tests after every major milestone.

Support:

cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure

Use the appropriate configuration flags for multi-configuration
generators.

============================================================
20. PERFORMANCE BENCHMARKING
============================================================

Create a reproducible benchmarking suite.

Compare:

- AST interpreter
- Bytecode virtual machine
- Optimized bytecode virtual machine

Use workloads such as:

- Recursive Fibonacci
- Iterative Fibonacci
- Large arithmetic loops
- Prime number generation
- Array sorting
- Matrix operations
- Repeated function calls
- String operations
- Heap allocation workloads

Measure where available:

- Execution time
- Compilation time
- Peak memory usage
- Bytecode size
- Instruction count
- Garbage collection frequency
- Optimization effect

Use release builds, warm-up runs and multiple measured
iterations.

Report median timings and variability.

Separate compilation time from execution time.

Verify equivalent program results before comparing timings.

Generate:

- CSV results
- JSON results
- Markdown benchmark report
- Performance charts when dependencies are available

Document hardware and software configuration.

Never invent benchmarks or performance improvements.

If a metric cannot be measured, explicitly mark it unavailable.

============================================================
21. VS CODE EXTENSION
============================================================

Create a functional VS Code extension for Aadi.

Include:

- .aadi file recognition
- Syntax highlighting
- Keyword highlighting
- String highlighting
- Comment highlighting
- Function highlighting
- Bracket matching
- Auto-closing brackets
- Code snippets
- Run Aadi file command
- Check Aadi file command
- Compiler diagnostics integration

Make the compiler path configurable.

Provide instructions to run the extension locally and
package it when the required tooling is available.

Do not publish the extension automatically.

============================================================
22. WEB-BASED PLAYGROUND
============================================================

After the core compiler and VM pass their acceptance tests,
build a browser-based playground for Aadi.

Technology:

- React
- TypeScript
- Vite
- WebAssembly
- Emscripten
- CodeMirror or Monaco Editor

Compile the actual C++ Aadi implementation to WebAssembly.

Do not create a separate fake JavaScript interpreter.

Design a polished developer-focused interface with an
original visual identity.

Include:

- Source code editor
- Syntax highlighting
- Run button
- Stop button
- Example program selector
- Output console
- Error panel
- Token viewer
- AST visualizer
- Bytecode viewer
- Execution engine selector
- Optimization level selector
- Execution time display
- Dark and light themes
- Download source file option

Run programs inside a Web Worker.

Implement instruction and memory limits.

Keep the interface responsive during long-running programs.

Allow the worker to be terminated and restarted.

Do not send user code to external servers.

If WebAssembly dependencies are unavailable, implement the
real integration source and build instructions, explicitly
record the unverified status, and continue other tasks.

Never substitute mocked execution results.

============================================================
23. DOCUMENTATION
============================================================

Create professional documentation suitable for GitHub.

README.md must include:

- Project description
- Motivation
- Features
- Language syntax examples
- Architecture diagram using Mermaid
- Compiler pipeline
- Installation instructions
- Windows setup
- Linux setup
- macOS setup
- Build instructions
- Execution instructions
- CLI reference
- Testing instructions
- Benchmark methodology and measured results
- Project structure
- Known limitations
- Future improvements
- Contribution guidelines

Create:

docs/
├── LANGUAGE_SPEC.md
├── GRAMMAR.md
├── ARCHITECTURE.md
├── LEXER.md
├── PARSER.md
├── AST.md
├── TYPE_SYSTEM.md
├── INTERPRETER.md
├── BYTECODE.md
├── VIRTUAL_MACHINE.md
├── MEMORY_MANAGEMENT.md
├── OPTIMIZATIONS.md
├── STANDARD_LIBRARY.md
├── ERROR_CODES.md
├── BENCHMARKS.md
├── BUILD_GUIDE.md
├── TESTING.md
├── DESIGN_DECISIONS.md
└── INTERVIEW_PREPARATION.md

Documentation must match the actual implementation.

Include diagrams, worked examples and explanations of
important design trade-offs.

Use an MIT license template with a clearly identified
placeholder for the copyright owner if not known.

============================================================
24. INTERVIEW PREPARATION DOCUMENT
============================================================

Create docs/INTERVIEW_PREPARATION.md specifically to help
the project owner understand and explain the project.

Include at least 50 technical interview questions with
detailed answers based on the actual source code.

Cover:

- What happens when an Aadi program executes?
- Why use C++20?
- How does lexical analysis work?
- Why choose recursive descent parsing?
- How is operator precedence implemented?
- What is an AST?
- How are symbol tables implemented?
- How does lexical scoping work?
- How does static type checking work?
- How are recursive functions executed?
- How does the operand stack work?
- How do call frames work?
- How does bytecode differ from machine code?
- How is garbage collection implemented?
- How are memory leaks prevented?
- How are compiler optimizations performed?
- Why might a VM outperform a tree-walk interpreter?
- What is the complexity of each compiler phase?
- What are the limitations of the implementation?
- How would native code generation be added?

Reference actual files, classes and functions.

Also include:

- A 30-second project explanation
- A 2-minute project explanation
- A 10-minute technical walkthrough
- A suggested live demonstration
- A guide to tracing one program through every compiler phase
- Resume bullet templates using verified measurements only
- A list of concepts the developer must understand

Do not invent personal contributions, deployment statistics,
user numbers or performance results.

============================================================
25. CONTINUOUS INTEGRATION
============================================================

Create GitHub Actions workflows for:

- Linux build
- Windows build
- macOS build
- Automated tests
- Debug and release configurations
- Formatting checks
- Sanitizer checks where supported

Keep optional playground dependencies separate from the
core compiler build.

Provide local equivalents of CI commands.

Do not claim remote CI passed unless it was actually run.

============================================================
26. CODE QUALITY REQUIREMENTS
============================================================

Use modern, readable and maintainable C++20.

Follow:

- RAII
- Const correctness
- Explicit ownership
- Appropriate smart pointers
- Clear interfaces
- Separation of concerns
- Consistent naming conventions
- Meaningful comments
- Minimal global mutable state
- Appropriate error handling
- Modular design
- Efficient data structures

Avoid:

- Unnecessary abstractions
- Excessive inheritance
- Repeated code
- Unchecked memory accesses
- Platform-specific assumptions
- Silent failures
- Empty placeholder implementations
- Hardcoded example outputs
- Fake benchmark results
- Ignoring compiler warnings

Enable strong compiler warnings.

Use AddressSanitizer and UndefinedBehaviorSanitizer on
supported configurations.

Explain non-obvious implementation decisions in comments.

============================================================
27. DEVELOPMENT MILESTONES
============================================================

Complete development in the following order.

MILESTONE 1
Project setup, build system, specifications, common utilities
and automated testing infrastructure.

MILESTONE 2
Lexer, tokens, source locations and lexical diagnostics.

MILESTONE 3
Parser, AST, expression precedence and syntax diagnostics.

MILESTONE 4
Semantic analysis, symbol tables, scope resolution and
static type checking.

MILESTONE 5
Functional tree-walk interpreter, control flow, functions,
recursion, arrays, strings and standard library.

MILESTONE 6
CLI and interactive REPL.

MILESTONE 7
Bytecode format, bytecode compiler, serialization,
validation and disassembler.

MILESTONE 8
Stack-based virtual machine, function calls, execution
tracing and differential tests.

MILESTONE 9
Custom mark-and-sweep garbage collector, resource limits
and memory safety testing.

MILESTONE 10
Compiler optimizations and optimization correctness tests.

MILESTONE 11
Example programs, comprehensive test suite and benchmarks.

MILESTONE 12
VS Code extension.

MILESTONE 13
WebAssembly integration and browser playground.

MILESTONE 14
Documentation, CI workflows, interview preparation,
final testing and repository cleanup.

After every milestone:

1. Compile the implementation.
2. Run relevant tests.
3. Fix failures.
4. Verify previously working functionality.
5. Update PROGRESS.md.
6. Continue to the next milestone automatically.

Do not wait for approval between ordinary development
milestones.

Keep the project in a buildable state wherever possible.

============================================================
28. FINAL ACCEPTANCE CRITERIA
============================================================

Before declaring the project complete, verify that:

- The core project builds from a clean directory.
- The implementation does not require a parser generator.
- The lexer produces correct tokens.
- The parser builds a valid AST.
- The semantic analyzer rejects invalid programs.
- The type checker is functional.
- The interpreter executes valid programs.
- The bytecode compiler generates real bytecode.
- The virtual machine independently executes bytecode.
- Serialized bytecode can be loaded and executed.
- The garbage collector reclaims unreachable objects.
- Optimization preserves program behavior.
- Both execution engines agree on tested programs.
- The REPL preserves state between commands.
- All valid example programs execute successfully.
- Invalid programs produce useful diagnostics.
- Automated tests pass in the available environment.
- Benchmarks report actual measurements.
- Documentation matches the implementation.
- The VS Code extension is functional or clearly marked
  as unverified if tooling is unavailable.
- The browser playground executes the real compiler or
  is clearly marked as incomplete if blocked.

Create a final file named PROJECT_REPORT.md containing:

- Implemented features
- Architecture summary
- Build status
- Exact number of tests executed
- Passed and failed tests
- Benchmark results
- Memory safety check results
- Known limitations
- Unverified platforms
- Remaining work
- How to run every component
- How to demonstrate the project in an interview

Do not mark incomplete components as complete.

============================================================
29. FINAL EXECUTION INSTRUCTION
============================================================

Start working immediately.

First inspect the workspace and available development tools.

Then create PROJECT_PLAN.md, AGENTS.md and PROGRESS.md.

Immediately proceed to implementation.

Do not return only a theoretical explanation or a roadmap.

Create the actual functioning project in the current workspace.

You have authority within the current project directory to
create and modify project files, compile code, execute tests,
debug issues and improve the implementation.

Use your engineering judgment to solve technical problems.

Prioritize a correct, thoroughly tested compiler and virtual
machine before optional visual features.

Continue until the project is complete or a genuine external
blocker prevents further progress.