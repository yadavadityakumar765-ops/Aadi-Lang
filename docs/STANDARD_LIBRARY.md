# Native functions

Both engines use nativeType in check.hpp and native in value.hpp. N denotes matching int or float operands, T any storable type.

| Calls | Result and behavior |
|---|---|
| print(...), println(...) | void. Separate values by spaces and append a newline |
| input() | string. Read one line, empty on EOF |
| abs(N), min(N,N), max(N,N) | N. Minimum signed integer cannot be negated |
| sqrt(N), pow(N,N) | float. Negative roots and nonfinite powers fail |
| floor(N), ceil(N), round(N) | float. Ties round away from zero |
| len(string), len(T[]) | int byte or element count |
| upper(string), lower(string), trim(string) | string. Byte-oriented case or whitespace changes |
| substring(string,int,int) | string from start and length. Excess length clips, invalid start or negative length fails |
| contains(string,string) | bool substring search |
| split(string,string) | string[] preserving empty fields. Empty delimiters fail |
| push(T[],T), pop(T[]) | Append and return void, or remove and return T. Empty pop fails |
| sort(T[]), reverse(T[]) | Mutate in place and return void. Sort requires scalar finite keys |
| toInt, toFloat, toBool | One scalar argument, explicit conversion. Invalid text or out-of-range integers fail. Boolean strings must be true or false |
| toString(T) | string using print formatting |
| assert(bool) | void or an assertion error |
| clock() | float monotonic seconds with unspecified origin |

## Dictionaries

For a dict<T>, len returns an int, keys returns a sorted string[] snapshot, has takes a string key and returns bool, and remove takes a string key and returns whether the dictionary changed. Index assignment inserts a missing key. Reading or incrementing a missing key raises a runtime error.
