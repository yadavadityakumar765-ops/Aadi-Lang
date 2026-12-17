# Engineering decisions

- A handwritten precedence parser keeps the grammar visible. Nodes own their children. This simplifies lifetime management at the cost of subtree copies.
- Resolved keys include a serial number and the original name. They make traces readable and avoid accidental shadowing, but ordered maps cost more than numeric slots.
- Both backends share checked operators and native calls. Independent expected outputs remain essential because differential tests cannot detect a bug shared by both engines.
- The array registry uses ownership counts to identify roots and explicit marking for reachability. This handles temporary values across native calls. Accounting covers logical array storage only.
- Browser execution compiles the same driver with Emscripten. A new worker per action separates program state and makes immediate cancellation possible.
