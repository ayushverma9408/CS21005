# Lab VII — Object-Oriented Programming in C++

**Course:** CS-21005 — Object-Oriented Programming  
**Institute:** National Institute of Technology Silchar  
**Semester:** 3rd | **Section:** A | **Department:** CSE  
**Date on lab sheet:** 09 September 2026  
**Language:** C++17

Lab VII practices constructors, destructors, inline functions, static data members, vectors, references, dynamic memory, STL algorithms and object-oriented design. Each question is implemented in a separate program.

## Program index

| Q | Source file | Main concepts |
|---|---|---|
| 1 | `Q1_student_management.cpp` | Constructor, inline function, static counter, vector, highest percentage |
| 2 | `Q2_employee_management.cpp` | Automatic IDs, static member, constructor, destructor, vector search |
| 3 | `Q3_bank_account_management.cpp` | Constructor, inline deposit/display, reference parameter, vector |
| 4 | `Q4_dynamic_array_management.cpp` | `new[]`, `delete[]`, constructor, destructor, references |
| 5 | `Q5_dictionary_management.cpp` | Static count, constructors, vector CRUD, `auto` |
| 6 | `Q6_quiz_management.cpp` | Constructor, inline answer check, static question count, vector |
| 7 | `Q7_library_management.cpp` | Static book count, inline issue/return, `auto`, vector search |
| 8 | `Q8_shopping_cart.cpp` | Constructor, inline cost, vector, reference to maximum-price product |
| 9 | `Q9_result_processing.cpp` | Array member, constructor, inline calculations, vector, highest percentage |
| 10 | `Q10_inventory_management.cpp` | Static count, constructors, vector CRUD, `auto`, references, sorting |

## Concepts you must understand

### 1. Constructor
A constructor is a special member function with the same name as its class. It is called automatically when an object is created and initializes that object's data members.

Example:
```cpp
Student(int r, string n, double m)
    : roll(r), name(n), marks(m) {}
```
The syntax after the colon is a **member initializer list**. It initializes members directly.

### 2. Destructor
A destructor is called automatically when an object is destroyed. Its name is the class name preceded by `~`. It has no return type and takes no parameters.

```cpp
~Array() {
    delete[] a;
}
```
A destructor is useful for releasing resources owned by an object. Do not manually call a destructor for an ordinary object.

### 3. Inline function
An inline function is a function declared with the `inline` keyword or defined inside a class. The compiler may substitute the function body at the call site, but this is not guaranteed. Inline is a request/ODR property, not a promise that execution will be faster.

### 4. Static data member
A static data member belongs to the class, not to an individual object. All objects share one copy. It is defined outside the class:

```cpp
class Student {
    static int count;
};
int Student::count = 0;
```
Use `Student::count` or a public static member function to access it.

### 5. Vector
`vector<T>` is a dynamic sequence container. It can grow as elements are inserted.

- `push_back(x)`: append a copy/moved value.
- `emplace_back(args...)`: construct an object at the end.
- `size()`: number of elements.
- `begin()`, `end()`: iterator range.
- `erase(it)`: remove the element at an iterator.

### 6. References
A reference is an alias for an existing variable. A function parameter such as `const double &amount` avoids making a copy and prevents the function from modifying the referred value. A non-const reference can modify the caller's variable.

### 7. Dynamic memory
`new int[n]` allocates an array dynamically. The matching release operation is `delete[]`. Every successful `new[]` must have exactly one corresponding `delete[]`. Avoid shallow copying raw owning pointers; Q4 disables copying for this reason.

### 8. STL algorithms and auto
- `find_if(first, last, condition)` returns an iterator to the first matching element, or `last` if none is found.
- `sort(first, last, comparator)` sorts a range.
- `auto` lets the compiler infer a variable's type, especially useful for iterators.
- Range-based loops such as `for (const auto &x : items)` avoid unnecessary object copies.

## Question-wise logic

### Q1 — Student Management
- Each Student stores roll number, name and marks (assumed out of 100).
- Constructor initializes all fields and increments the shared static counter.
- Inline `percentage()` returns the marks as a percentage because the maximum is 100.
- Store students in a vector and scan it to find the highest percentage.

**Time:** (O(n)) to find the topper; **extra space:** (O(1)), excluding stored records.

### Q2 — Employee Management
- Static `nextId` generates IDs beginning at 1001.
- Constructor assigns the next ID and stores name and salary.
- Employee objects are created directly in the vector using `emplace_back`.
- Search by generated ID using a loop.
- The destructor prints a message when each employee object is destroyed as the vector goes out of scope.

**Important:** The vector reserves capacity before insertion to avoid reallocations, keeping the destructor demonstration straightforward. In general, vector reallocation can move elements and destroy old element instances.

### Q3 — Bank Account
- Constructor initializes account number, customer and opening balance.
- Inline `deposit()` validates and adds a positive amount.
- `withdraw(const double &amount)` accepts the requested amount by const reference and checks the balance before deduction.
- Accounts are stored in a vector and located by account number.

**Safety check:** Do not allow a withdrawal greater than the current balance.

### Q4 — Dynamic Array
- `a` points to a dynamically allocated integer array.
- `sz` tracks the number of stored elements; `cap` tracks maximum capacity.
- Insert appends if space exists.
- Delete shifts later elements one position left.
- Search returns the index or -1.
- Destructor releases the array with `delete[]`.

The constructor argument is the array's **capacity**; the initial logical size is zero. The copy constructor and copy assignment operator are deleted to prevent two objects from owning and deleting the same pointer.

**Complexities:** Insert at end (O(1)); delete by index (O(n)); search (O(n)); display (O(n)).

### Q5 — Dictionary Management
- Each entry stores a word, meaning and part of speech.
- Static count increases on construction and decreases when an entry is deleted.
- The menu supports add, search, update, delete and display.
- `find_if` and `auto` are used to locate entries in the vector.
- Duplicate words are rejected; use Update to change an existing entry.

**Complexity:** Search/update/delete are (O(n)) due to vector traversal.

### Q6 — Quiz Management
- Each Question stores its text, four options and correct option letter.
- Constructor increments the static question count.
- Inline `checkAnswer()` compares the user's choice with the correct answer.
- Score changes by +2 for correct and -0.5 for incorrect answers.

**Score:** (2C - 0.5W), where C is correct answers and W is incorrect answers.

### Q7 — Library Management
- Each Book stores ID, title, author, price and availability.
- New books begin as available.
- Inline `issue()` changes available to issued; `returnBook()` changes issued to available.
- `find_if` with `auto` searches by ID or exact title.
- Static count tracks the number of constructed books in this program.

### Q8 — Shopping Cart
- Each Product stores ID, name, unit price and quantity.
- Inline `cost()` returns unit price multiplied by quantity.
- Sum each product cost to calculate the bill.
- `max_element` identifies the product with the highest unit price.
- A const reference binds to that product without copying it.

**Note:** “Most expensive” here means highest unit price, not highest line total.

### Q9 — Result Processing
- Each Result stores roll, name and five subject marks in an array.
- Inline functions calculate total, percentage and grade.
- Assumption: every subject is out of 100, so maximum total is 500.
- The program scans the vector to display the student with the highest percentage.
- Grade bands are illustrative: A+ ≥90, A ≥80, B ≥70, C ≥60, D ≥50, E ≥40, otherwise F. Adjust them if your instructor specifies a different grading scale.

### Q10 — Inventory Management
- Each Item stores code, name, quantity and price.
- Static count increases on construction and decreases when an item is erased.
- Menu supports add, update, delete, search, sort by item code and display.
- `auto` is used for iterators and range-based traversal.
- `sort` uses a lambda comparator to order records by code.

**Complexities:** Search/update/delete and duplicate checking (O(n)); sorting (O(n\log n)).

## Compile and run

Compile each source file separately because every file has its own `main()`.

```bash
g++ -std=c++17 Q1_student_management.cpp -o q1
./q1
```

On Windows PowerShell:
```powershell
g++ -std=c++17 Q1_student_management.cpp -o q1.exe
./q1.exe
```

Change the filename and output executable for the other questions.

## Common mistakes to avoid

1. Defining a static data member only inside the class without its required out-of-class definition (unless using an appropriate C++17 `inline static` declaration).
2. Confusing a static member with an ordinary per-object member.
3. Forgetting that a destructor has no return type and takes no arguments.
4. Using `delete` instead of `delete[]` for memory allocated with `new[]`.
5. Forgetting to check vector search results against `end()`.
6. Returning a reference or pointer to a local variable.
7. Accidentally copying a class that owns a raw dynamic pointer.
8. Using `cin >> name` when names can contain spaces; use `getline()`.
9. Updating a record count incorrectly when deleting an entry.
10. Forgetting that vector erasure invalidates iterators/references at and after the erased position.

## Viva questions

1. What is the difference between a constructor and a destructor?
2. Can a constructor be overloaded?
3. Can a destructor be overloaded?
4. What is a static data member and why is it shared?
5. What is an inline function? Does `inline` guarantee inlining?
6. What is the difference between a reference and a pointer?
7. What is the difference between `new` and `new[]`?
8. Why must `delete[]` match `new[]`?
9. What is the difference between `push_back` and `emplace_back`?
10. What does `auto` do?
11. What does `find_if` return if no element matches?
12. Why can vector reallocation invalidate references and iterators?
13. What is a member initializer list?
14. Why is copying disabled in the dynamic-array class?
15. What is the difference between a class and an object?

---
*Each question is a standalone C++17 program. The examples are educational implementations and keep data in memory only; they do not use file or database storage.*
