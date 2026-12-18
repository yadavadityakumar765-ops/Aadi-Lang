# Aadi 0.3.0 guide

## Import another file

Put the following in math.aadi.

```aadi
fn twice(x: int) -> int { return x * 2; }
```

Save the following as main.aadi in the same folder. Run it with `aadi run main.aadi`.

```aadi
import "math.aadi";
print(twice(21));
```

Imports precede declarations and statements. Paths resolve relative to the importing file and must stay inside the entry file's directory tree. A depth-first traversal loads each canonical path once and rejects cycles. Modules share one namespace. Top-level statements in dependencies run before the importing script. Compilation embeds the resolved code into the bytecode. A saved program can run without its original modules.

## Install a local library

In a project directory run `python3 /path/to/Aadi-Lang/scripts/aadi-pkg.py install /path/to/library`. The library needs a main.aadi file and an aadi.json file such as `{"name":"math","version":"1.0.0"}`. The installer copies .aadi files under packages/math and prints an import statement. Use list to see installed packages and verify to compare source files against the generated SHA-256 lock data. These local hashes detect modifications, but do not authenticate a publisher. Inspect a library before importing it. For local dependencies, add `"dependencies":{"math":"1.0.0"}` to a manifest and put the math source in a sibling directory named math. Import `"../math/main.aadi"` from the dependent library. Install resolves exact versions recursively and checks for cycles. Use `python3 scripts/aadi-pkg.py catalog` and `python3 scripts/aadi-pkg.py fetch geometry@1.0.0` from the repository root for the curated registry. Add `--offline` to use bundled copies. Both paths verify the SHA-256 in registry/index.json.

## File access and errors

Run a trusted program with `aadi run main.aadi --data-dir ./data` after creating the data directory. The same flag works for exec. Use a dedicated, trusted directory that other processes cannot modify during execution. The interpreter rejects subdirectories, links and special files. Files are limited to 8 MiB. This is a convenience boundary, not a system sandbox.

```aadi
try {
    writeFile("message.txt", "Hello");
    appendFile("message.txt", "!");
    print(readFile("message.txt"));
} catch (reason) {
    print(reason);
}
```

writeFile replaces content. appendFile adds bytes at the end. fileExists returns bool. readFile returns a string. The REPL and browser do not grant access to host files.

Use `throw "message";` to raise a string. The nearest active catch receives the message. File and JSON errors are catchable. Type errors, arithmetic traps and resource limits still stop execution.

## JSON

jsonParse takes a string and returns an immutable json value. jsonGet selects a field by string key or an element by integer index. jsonText, jsonNumber and jsonBool extract a string, float or bool. jsonKind returns the type name, and jsonSize counts elements in an array or object. jsonStringify produces a string from JSON, primitives, arrays or dictionaries. Convert class instances to dictionaries first.

```aadi
let payload = jsonParse("{\"name\":\"Ada\"}");
print(jsonText(jsonGet(payload, "name")));
```

## Class members

Use private before a field or method to restrict it to the declaring class. Static fields need an initializer. Access static fields and methods with the class name. An overriding constructor can invoke its parent with super(arguments). Use super.method(arguments) to call a parent implementation. See parent.aadi in the example menu.

## Debugging

The VS Code extension offers keyword, built-in and document symbol completions. Trace Aadi File runs the VM with a 10,000-step limit and displays instructions and stack sizes. For interactive debugging, use `aadi debug main.aadi` in a terminal. Use `step` for one VM instruction, `break 5` to set the entry file breakpoint on line 5, `continue` to resume, `vars` to inspect values and `quit` to stop. Set additional breakpoints with break N. Use list to inspect them and clear to remove all.
