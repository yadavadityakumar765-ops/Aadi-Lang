# Array collection and ownership

Compiler nodes and frames use C++ value ownership. Each runtime holds a registry of shared array handles. A strong registry reference keeps an array allocated until a sweep. Heap::collect counts incoming edges from registered arrays. Any excess owners beyond those edges and the registry are roots, including operand stacks, variables, temporaries and native arguments.

An iterative worklist marks reachable arrays. Clearing unmarked elements breaks links before erase_if drops registry handles. Collection costs O(objects + elements) with average constant-time hashing. The threshold starts at 64 objects and becomes twice the survivor count plus 64. Allocation also retries the budget after collection.

Use `aadi run examples/gc.aadi --gc-stats` to see 500 reclaimed arrays and one survivor. The flag forces a final collection. --max-memory counts array headers and logical element sizes, excluding capacity, string payloads, stack and allocator overhead. Strings use value ownership. This is not a process-wide memory cap. Local slots can retain arrays until a function returns.
