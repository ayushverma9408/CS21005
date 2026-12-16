# Lab VI — Dictionary, Quiz and Information Management Systems

**Course:** CS-21005 — Object-Oriented Programming  
**Institute:** National Institute of Technology Silchar  
**Semester:** 3rd | **Section:** A | **Department:** CSE  
**Date on lab sheet:** 27 August 2026  
**Language:** C++17

This lab practices classes, objects, encapsulation, STL containers, searching and menu-driven programs. Each question is implemented in a separate source file.

## Programs

| Question | File | Main concepts |
|---|---|---|
| 1 | `Q1_simple_dictionary.cpp` | Class, object, map, key-value storage, searching |
| 2 | `Q2_quiz_system.cpp` | Classes, vector, question bank, scoring |
| 3 | `Q3_student_information_system.cpp` | Classes, objects, vector, linear search |
| 4 | `Q4_employee_information_system.cpp` | Classes, objects, vector, record lookup |
| 5 | `Q5_library_book_management.cpp` | Classes, objects, vector, record lookup |

## Core concepts

### 1. Class and object
A **class** is a user-defined blueprint that groups data members and member functions. An **object** is an instance of a class. For example, `Student` describes the fields and operations common to a student, while each `Student` object stores one student's record.

### 2. Encapsulation
Encapsulation combines related data and operations inside a class. In the management programs, the collection of records is private to its system class; the user interacts through public member functions such as `addStudent()` and `searchStudent()`.

### 3. STL containers
- `vector<T>`: dynamically sized sequence; used to store question and record objects.
- `map<string, string>`: stores dictionary entries as key-value pairs and keeps keys sorted.
- `push_back()`: appends a new element to a vector.
- `find()`: searches for a key in a map.

### 4. Searching
Student, employee and book records use **linear search**: examine records one by one until the requested ID is found or the collection ends. The dictionary uses `map::find()`, which has logarithmic lookup complexity.

## Program logic

### Q1 — Simple dictionary
1. Create a `Dictionary` class containing a map from word to meaning.
2. Read a word and its meaning; assign `words[word] = meaning`.
3. Search with `words.find(word)`.
4. If the returned iterator is not `words.end()`, print its meaning; otherwise print “Word not found”.
5. If a word is inserted again, its meaning is updated.

**Complexity:** map insertion/search is (O(\log n)); displaying all entries is (O(n)).

### Q2 — Quiz system
1. Each `Question` stores question text, four options and the correct option letter.
2. `Quiz` stores all questions in a vector.
3. Display each question and its options, then read the user's choice.
4. Add 2 for a correct answer; subtract 0.5 for an incorrect or invalid option.
5. Print the final score. The score may be negative if enough answers are incorrect.

**Scoring formula:**  
`score = 2 × correct answers − 0.5 × incorrect answers`

**Maximum score:** `2 × number of questions`.

### Q3 — Student information system
1. A `Student` object stores roll number, name and marks.
2. `StudentSystem` stores multiple Student objects in a vector.
3. Before insertion, check that the roll number is not already present.
4. Search each record by roll number and display the matching object.

**Complexity:** insertion with duplicate check and search are (O(n)) for (n) stored students.

### Q4 — Employee information system
1. An `Employee` object stores employee ID, name, designation and salary.
2. `EmployeeSystem` maintains a vector of employees.
3. Reject a duplicate employee ID.
4. Search by ID and display all fields of the matching employee.

**Complexity:** insertion with duplicate check and search are (O(n)).

### Q5 — Library book management
1. A `Book` object stores book ID, title, author and price.
2. `Library` maintains a vector of books.
3. Reject a duplicate book ID.
4. Search by ID and display the matching book's details.

**Complexity:** insertion with duplicate check and search are (O(n)).

## Compile and run

Run these commands from the Lab 06 directory. Replace the filename with the program you want to execute.

```bash
g++ -std=c++17 Q1_simple_dictionary.cpp -o q1
./q1
```

For Windows PowerShell:

```powershell
g++ -std=c++17 Q1_simple_dictionary.cpp -o q1.exe
./q1.exe
```

## Important input-handling note

The programs use `getline(cin >> ws, name)` when reading text so names and titles containing spaces can be accepted. The sample programs keep records in memory only; records are not saved to a file and are lost when the program exits.

## Viva preparation

1. **What is a class?** A blueprint that defines data members and member functions.
2. **What is an object?** An instance of a class.
3. **What is encapsulation?** Bundling data and the functions that operate on it in one unit, with controlled access.
4. **Why use a vector?** It can grow dynamically as records are added.
5. **What is linear search?** Checking elements one by one until a match is found or the collection ends.
6. **What is the time complexity of linear search?** (O(n)) in the worst case.
7. **What is a map?** An associative container that stores key-value pairs ordered by key.
8. **What is the average lookup complexity of an unordered map?** (O(1)) average; this lab's dictionary uses an ordered map, whose lookup is (O(\log n)).
9. **Why check duplicate IDs?** To ensure each record can be identified unambiguously.
10. **What is the difference between `cin >>` and `getline()`?** Formatted extraction stops at whitespace; `getline()` reads a complete line.

## Quick revision

| Program | Data structure | Lookup key | Search complexity |
|---|---|---|---|
| Dictionary | `map` | Word | (O(\log n)) |
| Quiz | `vector<Question>` | Sequential question number | (O(1)) per indexed question |
| Student system | `vector<Student>` | Roll number | (O(n)) |
| Employee system | `vector<Employee>` | Employee ID | (O(n)) |
| Library system | `vector<Book>` | Book ID | (O(n)) |

---
*Use each source file independently; every file contains its own `main()` function.*
