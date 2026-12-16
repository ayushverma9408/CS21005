# CS21005 — C Programming Lab

> Coursework repository for the CS21005 C Programming laboratory.

The programs are grouped by their original lab sheets. Each exercise is kept as a separate source file to make compiling, testing and revision straightforward.

## Repository layout

```text
CS21005/
├── LAB PROGRAMS_/
│   ├── LAB 1/       # Number problems, functions, arrays and recursion
│   ├── LAB 2/       # Number-to-word, Fibonacci, factorial, validation
│   └── LAB 3/       # String/memory functions and array operations
├── .gitignore
└── README.md
```

## Topics covered

| Lab | Topics |
|---|---|
| Lab 1 | Palindrome, Fibonacci, prime, Armstrong, perfect and strong numbers; Catalan numbers; GCD/LCM; functions, arrays and recursion |
| Lab 2 | Number-to-English conversion, Fibonacci, factorial, floating-point handling and password validation |
| Lab 3 | String comparison, swapping, memory comparison/copying, largest element, array reversal/search and series |

## Compile and run

Install GCC, then compile an individual program from the repository root:

```bash
gcc "LAB PROGRAMS_/LAB 1/1-b-fibb.c" -std=c11 -Wall -Wextra -o fibonacci
./fibonacci
```

For Windows PowerShell:

```powershell
gcc "LAB PROGRAMS_/LAB 1/1-b-fibb.c" -std=c11 -Wall -Wextra -o fibonacci.exe
.\fibonacci.exe
```

Change the source path and output name for the exercise you want to run.

## Repository conventions

- Keep one program per question.
- Preserve original lab and question numbering.
- Use descriptive filenames for newly added exercises.
- Add a brief comment at the top of each new source file.
- Do not commit executables, object files or temporary IDE files.

## Language and tools

- **Language:** C
- **Standard:** C11
- **Compiler:** GCC / any C11-compatible compiler
