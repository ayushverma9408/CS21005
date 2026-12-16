# C Programming Labs — CS-21005

This section contains the earlier C programming assignments (Labs 1–3). Each lab now has a detailed teaching README, alongside the original question-wise C source files.

## Lab index

| Lab | Main topics | Detailed guide |
|---|---|---|
| Lab 1 | Functions, palindrome/prime/Armstrong/perfect/strong numbers, Catalan numbers, GCD/LCM, patterns and recursion | [Open Lab 1 README](LAB%201/README.md) |
| Lab 2 | Integer-to-words, large Fibonacci, large factorial, floating-point validation and password validation | [Open Lab 2 README](LAB%202/README.md) |
| Lab 3 | Void pointers, generic memory operations, memcmp/memcpy, array algorithms, function pointers and fast power | [Open Lab 3 README](LAB%203/README.md) |

## How each lab is organized

- **README.md** — question index, concept explanations, step-by-step logic, dry runs, sample cases, complexity, common mistakes, viva questions and compile instructions.
- **Question source files** — standalone C programs, generally one file per question/sub-question.
- **Corrections** — important bugs found during review are fixed in the corresponding source file and described in its guide.

## Compile and run

Compile one source file at a time because each program has its own `main()`.

```bash
gcc -std=c11 -Wall -Wextra filename.c -o program
./program
```

For uppercase extensions such as `.C`, use the exact filename on case-sensitive systems.

## Important learning notes

- Labs 1 and 2 focus on functions, loops, recursion, arithmetic and input validation.
- Lab 3 introduces byte-level memory operations and generic programming techniques in C.
- A `void *` alone does not make a function fully generic: operations such as maximum/search also need a comparison rule appropriate for the data type.
- `memcmp()` compares bytes, not numeric values. See the Lab 3 guide before using it to compare integers or floating-point values.

---

*The goal is to make every lab understandable as a lesson, not merely a collection of source files.*
