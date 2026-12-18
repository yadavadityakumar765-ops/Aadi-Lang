# Classes and dictionaries

In Aadi 0.2.0 a class groups data with the methods that operate on it. A dictionary lets you look up values by name. Both share their contents when assigned or passed to a function.

## Create your first object

```aadi
class Student {
    let name: string;
    let age: int;

    fn constructor(name: string, age: int) {
        this.name = name;
        this.age = age;
    }

    fn introduce() -> void {
        print("Hello, I am " + this.name);
    }
}

let student = new Student("Aditya", 18);
student.introduce();
```

The output is **Hello, I am Aditya**. Each call to `new` creates independent storage. The constructor receives the new instance as `this`. In `this.name = name`, the left side is a field and the right side is a parameter.

Fields are public. Declare them with `let` and an explicit type. An integer or float starts at zero, a boolean starts false and a string starts empty. Assign object, array and dictionary fields before reading them. Reading an uninitialized reference raises a runtime error.

A class with no constructor accepts zero arguments unless it inherits one. Constructors return void and may omit the return annotation. Call them only through `new`.

## Inherit and override

```aadi
class Animal {
    let name: string;
    fn constructor(name: string) { this.name = name; }
    fn speak() -> string { return this.name; }
}
class Dog extends Animal {
    fn speak() -> string { return this.name + " says woof"; }
}
fn greet(animal: Animal) -> void {
    print(animal.speak());
}
greet(new Dog("Milo"));
```

The output is **Milo says woof**. The parameter has type Animal. The receiver is a Dog at runtime, so Aadi chooses the Dog implementation. Overrides must match the inherited parameter and return types. You can extend one class, and cycles are rejected.

A subclass inherits its parent's constructor unless it defines its own. A replacement constructor is responsible for initializing inherited fields. In 0.3.0 the constructor can call super with explicit arguments. Members may be private or static. Overloading is unsupported.

## Look up values by key

```aadi
let scores: dict<int> = {"Ada": 10, "Lin": 8};
scores["Ada"] += 2;
scores["Jo"] = 9;
remove(scores, "Lin");
print(keys(scores), scores["Ada"], len(scores));
```

This prints **[Ada, Jo] 12 2**. Keys are strings. Each dictionary holds one value type, including arrays, objects or nested dictionaries. Nonempty literals infer the type from their first value. Use an annotation for an empty dictionary, for example `let totals: dict<int> = {};`.

| Operation | Result |
|---|---|
| `d[key] = value` | Insert or replace a value. Duplicate literal keys keep the last value. |
| `d[key]` | Return the value or raise an error for a missing key. Compound updates also require a key. |
| `has(d, key)` | Return a boolean without changing the dictionary. |
| `remove(d, key)` | Return true if a key was removed. |
| `keys(d)` | Return a new array of strings in sorted order. |
| `len(d)` | Count distinct keys. |

## Aliases and equality

```aadi
let first = {"count": 1};
let second = first;
second["count"]++;
print(first["count"], first == second);
```

The output is **2 true**. Equality for objects and dictionaries compares identity. A constant protects its binding, while fields and elements remain mutable.
