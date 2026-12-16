# CS21005 — C Programming Lab

A collection of C programming lab exercises, arranged by their original lab sheets.

## Repository structure

```text
CS21005/
├── LAB PROGRAMS_/
│   ├── LAB 1/     # Number problems, recursion, arrays and basic algorithms
│   ├── LAB 2/     # Functions, numeric and validation exercises
│   └── LAB 3/     # String/memory functions and array exercises
├── .gitignore
└── README.md
```

## Topics covered

- Number-based programs: prime, Fibonacci, Armstrong, perfect and strong numbers
- GCD, LCM and Catalan numbers
- Recursion and factorial
- Array operations and searching
- String and memory-related standard library functions
- Input validation and small problem-solving exercises

## Compile and run

Use GCC (or another C11-compatible compiler):

```bash
gcc "LAB PROGRAMS_/LAB 1/1-b-fibb.c" -std=c11 -Wall -Wextra -o fibonacci
./fibonacci
```

On Windows, run the generated `.exe` from the terminal:

```powershell
gcc "LAB PROGRAMS_/LAB 1/1-b-fibb.c" -std=c11 -Wall -Wextra -o fibonacci.exe
.\fibonacci.exe
```

## Repository conventions

- Keep each coursework question in its own source file.
- Preserve the original lab and question numbering.
- Do not commit generated executables or temporary build files.
- Add a short comment at the top of new programs describing the exercise.

## Language

C
