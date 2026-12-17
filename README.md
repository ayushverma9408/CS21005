# CS21005 — Object-Oriented Programming

<p align="center">
  <strong>National Institute of Technology Silchar</strong><br>
  B.Tech. Computer Science and Engineering · Third Semester · Professional Core
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Course-CS21005-blue?style=for-the-badge" alt="Course code">
  <img src="https://img.shields.io/badge/Repository-Laboratory%20Work-informational?style=for-the-badge" alt="Laboratory repository">
  <img src="https://img.shields.io/badge/Status-In%20Progress-orange?style=for-the-badge" alt="In progress">
</p>

## About

This repository contains programming exercises and practical implementations associated with **Object-Oriented Programming (CS21005)**. The official course is a third-semester Professional Core course; the repository preserves its existing C foundation exercises and C++ OOP practicals.

**L–T–P–C:** `2-0-2-3`  
**Prerequisite:** Programming and Data Structure  
**Primary language:** C++ (the repository also retains earlier C programming exercises)

## Official syllabus (NIT Silchar)

**Unit I — Fundamentals of C++ and OOP:** Introduction to C++; program structure; C vs. C++; tokens, identifiers, keywords and data types; input/output; control statements and loops; introduction to OOP.

**Unit II — Classes, Objects and Constructors:** Class and object creation; access specifiers; member functions; constructors and destructors; constructor types; static data members and member functions; scope resolution operator.

**Unit III — Inheritance and Polymorphism:** Inheritance and its types; constructors/destructors in inheritance; function and operator overloading; virtual functions; runtime polymorphism; base-class pointers and derived-class objects.

**Unit IV — Advanced OOP and File Handling:** Function and class templates; exception handling; STL introduction (`vector`, `list`, `map`); file handling with `ifstream`, `ofstream`, and `fstream`; real-world OOP applications.

## Repository practice coverage

The existing lab index preserves the C foundation exercises and C++ practicals already organized in this repository. The official course outline above is the authoritative theory syllabus; individual lab sheets determine the exact practical questions.

## Repository structure

The repository is organized according to its existing lab folders and practical groupings.

```text
CS21005/
├── LAB PROGRAMS/
│   ├── C LABS/
│   │   ├── LAB 1/ ... LAB 3/
│   └── OOP LABS/
│       ├── LAB 04/ ... LAB 11/
└── README.md
```

## Lab index

### C programming labs

| Lab | Main focus | Guide |
|---|---|---|
| 1 | Fundamental C programs, number properties, recursion and mathematical problems | [C Lab 1](LAB%20PROGRAMS/C%20LABS/LAB%201/) |
| 2 | Number-to-words conversion, large Fibonacci and factorial, string validation | [C Lab 2](LAB%20PROGRAMS/C%20LABS/LAB%202/) |
| 3 | String/memory functions, arrays, searching and series | [C Lab 3](LAB%20PROGRAMS/C%20LABS/LAB%203/) |

### C++ Object-Oriented Programming labs

| Lab | Main concepts | Guide |
|---|---|---|
| 4 | Number representation, arrays, memory, large-number addition and strings | [OOP Lab 4](LAB%20PROGRAMS/OOP%20LABS/LAB%2004/) |
| 5 | Matrix operations, matrix properties and Fibonacci matrix exponentiation | [OOP Lab 5](LAB%20PROGRAMS/OOP%20LABS/LAB%2005/) |
| 6 | Dictionary, quiz and information management systems | [OOP Lab 6](LAB%20PROGRAMS/OOP%20LABS/LAB%2006/) |
| 7 | Constructors, destructors, static members, dynamic arrays and management systems | [OOP Lab 7](LAB%20PROGRAMS/OOP%20LABS/LAB%2007/) |
| 8 | Time, contact/cart management, strings and statistics | [OOP Lab 8](LAB%20PROGRAMS/OOP%20LABS/LAB%2008/) |
| 9 | Function and operator overloading | [OOP Lab 9](LAB%20PROGRAMS/OOP%20LABS/LAB%2009/) |
| 10 | Single, multiple, multilevel, hierarchical and diamond inheritance | [OOP Lab 10](LAB%20PROGRAMS/OOP%20LABS/LAB%2010/) |
| 11 | Inheritance, polymorphism, virtual functions and virtual base classes | [OOP Lab 11](LAB%20PROGRAMS/OOP%20LABS/LAB%2011/) |

## What each lab folder contains

Where relevant to the experiment, lab documentation includes:

- Original problem statement and question numbering.
- Complete, readable, and runnable source files.
- Step-by-step explanation of the approach and important concepts.
- Sample input/output, observations, or screenshots of results.
- Diagrams, plots, or visualizations where they improve understanding.
- Time and space complexity for algorithmic programs.
- Common mistakes, edge cases, and viva questions with answers.

## Setup and running programs

**C programs**
```bash
gcc -std=c11 filename.c -o program
./program
```

**C++ OOP programs**
```bash
g++ -std=c++17 filename.cpp -o program
./program
```

## Repository conventions

- The repository intentionally keeps the earlier C labs and later C++ OOP labs together while separating them into clear parent folders.
- Original question-wise programs are retained wherever practical.
- Use each lab folder's README for individual compile commands, explanations, complexity notes and viva preparation.

- Preserve original assignment numbering and wording wherever possible.
- Keep each question or experiment in a separate file when practical.
- Document assumptions whenever an assignment sheet leaves implementation details unspecified.
- Do not mark an experiment complete until its source, explanation, and result have been checked.

## Author

**Ayush Verma**  
B.Tech. Computer Science and Engineering · NIT Silchar

---

<p align="center">
  <sub>CS21005 · Laboratory coursework · NIT Silchar</sub>
</p>
