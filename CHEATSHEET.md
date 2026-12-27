# C cheat sheet

Short summaries of the C covered while solving Advent of Code 2026, grouped by topic.

## File input

**Read a file line by line** (`<stdio.h>`): `fopen` returns a `FILE *`, or `NULL` on failure. `fgets` copies the next line into a buffer you provide and returns `NULL` when nothing is left. Finish with `fclose`.

```c
char line[256];
while (fgets(line, sizeof line, f) != NULL) { /* use line */ }
```

Pitfall: every call overwrites the same buffer, so copy a line if you need it later. The `\n` is kept; strip it with `line[strcspn(line, "\n")] = '\0';` (`<string.h>`).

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

## Conversions

**Text to integer** (`<stdlib.h>`): `long n = strtol(text, NULL, 10);` (base 10). Pitfall: it returns 0 when the text doesn't start with a number.

## Functions

**Passing arrays**: the function receives a pointer to the first element, not a copy, so pass the length separately. Changes to the elements are visible to the caller; plain values such as `int n` are copied. `const` prevents changes to the elements.

```c
int index_of_max(const int a[], int n);
```

Pitfall: inside the function, `sizeof a` is the size of a pointer, not of the array. Loop with `i < n`, not `i <= n`.

## Output

**Print values** (`<stdio.h>`): `printf("%d items\n", n);` The placeholder must match the type: `%d` int, `%ld` long, `%zu` size_t, `%f` double, `%c` char, `%s` string.

Pitfalls: a mismatched placeholder is undefined behaviour (`-Wall` warns). No newline is added automatically.
