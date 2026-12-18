# Resolution and types

Check first indexes function signatures. It then checks top-level statements and finally function bodies. Each scope is a map from a spelling to its declaration. lookup walks outward. bind generates a global or local key with a serial number, so an inner x never overwrites an outer x. A lookup costs up to O(depth × log bindings per scope).

An expression returns a type string. element removes one [] suffix. Assignments compare the resulting type exactly. Missing initializer types follow from the expression. `let a = [];` fails because there is no element evidence. `let a: int[] = [];` succeeds.

Class fields and methods are checked against the declared receiver type. A subclass can be passed where a base is expected. Overrides require the original signature. Mutable containers are invariant. The checker allows a dictionary literal to infer its value type or accept one from a declared target. Keys must be strings.
