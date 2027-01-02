# C cheat sheet

Short summaries of the C covered while solving Advent of Code 2026, grouped by topic.

## File input

**Read a file line by line** (`<stdio.h>`): `fopen` returns a `FILE *`, or `NULL` on failure. `fgets` copies the next line into a buffer you provide and returns `NULL` when nothing is left. Finish with `fclose`.

```c
char line[256];
while (fgets(line, sizeof line, f) != NULL) { /* use line */ }
```

Pitfall: every call overwrites the same buffer, so copy a line if you need it later. The `\n` is kept; strip it with `line[strcspn(line, "\n")] = '\0';` (`<string.h>`).

**Read a single line**: call `fgets` once, but still check for `NULL`; otherwise you use an uninitialised buffer when nothing was read.

```c
if (fgets(line, sizeof line, f) == NULL) { /* report and stop */ }
```

Pitfall: `fgets` stores at most `sizeof line - 1` characters plus `\0`. A longer line is cut off without an error, and the next `fgets` continues where it stopped.

## Program structure

**Headers and declarations**: the compiler reads top to bottom, so a function must be declared before it is called. `#include <stdio.h>` pastes in the declarations of library functions; for your own, define the function above its first use or put a prototype at the top.

```c
double half(int x);   // prototype: ends with ; and has no body
```

Pitfall: `#include` is not Python's `import`; there is no namespace, so you write `printf`, not `stdio.printf`. `man 3 printf` shows which header a function needs.

## Arrays

**Lookup table instead of a dict**: C has no built-in dict. If the keys are small non-negative integers, use an array with the key as index: `bool` for "seen or not", `int` for counts.

```c
int counts[1000] = {0};   // all zero
counts[key]++;            // valid keys: 0 to 999
```

Pitfalls: without `= {0}`, a local array holds leftover garbage. C doesn't check bounds, so check the key before indexing. `= {5}` sets only the first element to 5; the rest become 0.

**Characters as keys**: a `char` is a small integer, so it can index a lookup table directly. This gives an O(1) dict for single characters.

```c
int value[256] = {0};
value['x'] = 10;
int v = value[(unsigned char)c];   // the cast prevents a negative index
```

Pitfall: a missing key reads as 0, just like a stored 0. If that matters, fill the table with a value you never store, such as -1, or keep a separate `bool` array. String keys or large, sparse numbers need a real hash table.

**Find a minimum**: C has no infinity for `int`, so start at `INT_MAX` (`<limits.h>`), the largest possible `int`. Every smaller value then replaces it.

```c
int lowest = INT_MAX;
if (a[i] < lowest) { lowest = a[i]; index = i; }
```

Pitfall: when you repeat the search, reset `lowest` before each pass, or it keeps the old minimum.

## Conversions

**Text to integer** (`<stdlib.h>`): `long n = strtol(text, NULL, 10);` (base 10). Pitfall: it returns 0 when the text doesn't start with a number.

## Conditions

**Combine conditions**: `&&` (and), `||` (or), `!` (not). Evaluation stops as soon as the result is known, so put the check that protects the other one first.

```c
if (i < n && a[i] == 0) { /* a[i] is only read when i < n */ }
```

Pitfalls: single `&` and `|` work on bits, unlike in MATLAB. `0 < x < 10` compiles but is always true; write `0 < x && x < 10`.

## Functions

**Passing arrays**: the function receives a pointer to the first element, not a copy, so pass the length separately. Changes to the elements are visible to the caller; plain values such as `int n` are copied. `const` prevents changes to the elements.

```c
int index_of_max(const int a[], int n);
```

Pitfall: inside the function, `sizeof a` is the size of a pointer, not of the array. Loop with `i < n`, not `i <= n`.

**Return several values**: a function can't return an array, but it can return a struct, a type that groups named fields. Structs are copied as a whole when returned, passed or assigned.

```c
struct range { int lo; int hi; };                // note the final ;
struct range find_range(const int a[], int n);   // use: r.lo, r.hi
```

Pitfall: never return a local array. The caller gets a dangling pointer to memory that is no longer valid. For larger arrays, let the caller pass in an array to fill, as `fgets` does.

## Output

**Print values** (`<stdio.h>`): `printf("%d items\n", n);` The placeholder must match the type: `%d` int, `%ld` long, `%zu` size_t, `%f` double, `%c` char, `%s` string.

Pitfalls: a mismatched placeholder is undefined behaviour (`-Wall` warns). No newline is added automatically.
