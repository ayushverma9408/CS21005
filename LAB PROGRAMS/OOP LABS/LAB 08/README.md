# Lab 8 — OOP Laboratory

**Course:** CS-21005 — Object-Oriented Programming  
**Department:** CSE, NIT Silchar  
**Semester:** 3rd | **Section:** A  
**Lab date:** 17 September 2026  
**Language:** C++17

This folder contains one beginner-friendly C++ program for each of the five questions in Lab VIII. The aim is to practise classes, objects, member functions, constructors, vectors, strings, STL algorithms and basic statistical calculations.

## Programs

| Question | File | Main concepts |
|---|---|---|
| 1. Time Addition | `Q1_time_addition.cpp` | Classes, objects, member function, carry propagation |
| 2. Contact Management | `Q2_contact_management.cpp` | Class, vector, CRUD, sorting, lambda |
| 3. Shopping Cart | `Q3_shopping_cart.cpp` | Classes, vector, product records, CRUD |
| 4. Word Analyzer | `Q4_word_analyzer.cpp` | Strings, character classification, map, frequency |
| 5. Statistics Calculator | `Q5_statistics_calculator.cpp` | Vector, sorting, accumulation, min/max, statistics |

## How to compile and run

Run these commands from this directory (replace the filename as needed):

```bash
g++ -std=c++17 Q1_time_addition.cpp -o q1
./q1

g++ -std=c++17 Q2_contact_management.cpp -o q2
./q2

g++ -std=c++17 Q3_shopping_cart.cpp -o q3
./q3

g++ -std=c++17 Q4_word_analyzer.cpp -o q4
./q4

g++ -std=c++17 Q5_statistics_calculator.cpp -o q5
./q5
```

Compile each source file separately because every file has its own `main()`.

---

## Q1. Time Addition

### Idea

A `Time` object stores three integer fields: hours, minutes and seconds. The `add()` member function receives another `Time` object and returns a new object containing their sum.

### Carry handling

1. Add seconds. Every complete 60 seconds becomes one extra minute.
2. Add minutes and the seconds carry. Every complete 60 minutes becomes one extra hour.
3. Add hours and the minutes carry.
4. Keep the remaining seconds and minutes using remainder by 60.

For example:

```text
  02:45:50
+ 01:20:25
-----------
  04:06:15
```

Seconds: 50 + 25 = 75, so 1 minute is carried and 15 seconds remain. Minutes: 45 + 20 + 1 = 66, so 1 hour is carried and 6 minutes remain.

**Complexity:** O(1) time and O(1) auxiliary space.

**Note:** The program validates that minutes and seconds are in the range 0–59. Hours are allowed to exceed 23 because this is duration addition, not clock-time wraparound.

## Q2. Contact Management System

### Idea

Each `Contact` object stores a name, phone number and email. `ContactManager` owns a vector of contacts and provides menu-driven operations.

- **Add:** Read details and append a new object using `emplace_back()`.
- **Search:** Find a contact by exact name using linear search.
- **Update:** Locate the contact and replace its phone and email.
- **Delete:** Erase the matching vector element.
- **Sort:** Use `sort()` with a lambda that compares names.
- **Display:** Traverse the vector using a range-based loop.

**Complexity:** Search/update/delete are O(n); append is amortized O(1); sorting is O(n log n). Deleting an element from a vector can shift later elements, so it is O(n).

**Design choice:** Names are used as lookup keys in this simple lab version. Therefore duplicate names are rejected. A real contact application should use a unique contact ID because two people can share a name.

## Q3. Shopping Cart

### Idea

A `Product` stores an ID, name, unit price and quantity. The `ShoppingCart` class stores products in a vector.

- **Add:** Insert a product after checking that its ID is unique.
- **Remove:** Search by ID and erase the product.
- **Search:** Display the product matching an ID.
- **Update:** Change the unit price and quantity.
- **Display:** Print every item and calculate the total bill as price × quantity.

**Complexity:** Finding an item is O(n); vector insertion at the end is amortized O(1); erase is O(n); displaying and calculating the bill is O(n).

**Validation:** Negative prices and non-positive quantities are rejected. This is an in-memory cart; data is not saved after the program exits.

## Q4. Word Analyzer

### Idea

The `WordAnalyzer` class stores the sentence and provides separate functions for each count.

- **Words:** A `stringstream` extracts whitespace-separated tokens.
- **Vowels:** Count a, e, i, o, u without considering letter case.
- **Consonants:** Count alphabetic characters that are not vowels.
- **Digits:** Use `isdigit()`.
- **Spaces:** Count ordinary space characters.
- **Character frequency:** Store each character's count in a `map<char, int>`.

Punctuation is not counted as a vowel or consonant, but it is included in the character-frequency map. Character frequency is case-sensitive, so 'A' and 'a' are separate entries. Tabs and other whitespace separate words, but only ordinary spaces are included in the spaces count.

**Complexity:** The counting operations are O(n). Building and printing the ordered frequency map is O(n log k), where k is the number of distinct characters.

## Q5. Statistics Calculator

### Idea

The `Statistics` class stores values in a `vector<double>`.

- **Mean:** Sum all values and divide by the number of values.
- **Median:** Sort a copy. For odd n, take the middle value; for even n, take the average of the two middle values.
- **Variance:** Find the mean, square each deviation from the mean, add them and divide by n.
- **Standard deviation:** Take the square root of the variance.
- **Minimum/maximum:** Use `min_element()` and `max_element()`.

For the data 2, 4, 6:

- Mean = 4
- Median = 4
- Population variance = ((2−4)² + (4−4)² + (6−4)²) / 3 = 8/3
- Standard deviation = √(8/3)
- Minimum = 2, maximum = 6

**Important:** This program calculates **population variance** (divides by n). Sample variance uses n−1 instead. Follow the convention specified by your TA if one is given.

**Complexity:** Mean, variance, standard deviation, minimum and maximum are O(n). Median is O(n log n) because the program sorts a copy. Auxiliary space for median is O(n).

---

## Quick revision: important C++ concepts

| Concept | Where used | Meaning |
|---|---|---|
| Class | All five programs | User-defined blueprint containing data and functions |
| Object | All five programs | Instance of a class |
| Constructor | Q2, Q3, Q4, Q5 | Initializes an object |
| Member function | All five programs | Function belonging to a class |
| Vector | Q2, Q3, Q5 | Dynamic array from the STL |
| `emplace_back()` | Q2, Q3 | Constructs an element at the end of a vector |
| `erase()` | Q2, Q3 | Removes an element from a vector |
| Lambda | Q2 | Small unnamed function used for sorting |
| `map` | Q4 | Stores key-value pairs in sorted key order |
| `stringstream` | Q4 | Reads tokens from a string |
| STL algorithms | Q2, Q5 | `sort`, `count`, `accumulate`, `min_element`, `max_element` |

## Common mistakes to avoid

1. In time addition, do not forget to add the carry from seconds before normalizing minutes.
2. Do not confuse vector index with contact/product ID.
3. After finding an item, check for index `-1` before accessing the vector.
4. Use `getline(cin >> ws, name)` when reading a full name after numeric menu input.
5. Do not count punctuation as a consonant.
6. Distinguish ordinary spaces from all whitespace characters.
7. For an even number of observations, median is the average of the two middle sorted values.
8. Do not mix population variance (divide by n) with sample variance (divide by n−1).
9. Check that a vector is non-empty before calling `min_element`, `max_element`, or dividing by its size.

## Viva questions

1. **What is a class?** A user-defined type that groups data members and member functions.
2. **What is an object?** A runtime instance of a class.
3. **Why use a vector instead of a fixed array?** A vector can grow and shrink dynamically.
4. **What is the difference between `push_back()` and `emplace_back()`?** Both append an element; `emplace_back()` constructs it directly from the supplied arguments.
5. **What is the time complexity of linear search?** O(n).
6. **Why does vector erase take O(n)?** Elements after the erased position may need to shift left.
7. **What is a lambda function?** An unnamed function object, often used for short custom operations.
8. **Why is a map useful for character frequency?** It stores a count for each character and keeps keys ordered.
9. **What is the difference between mean and median?** Mean is the arithmetic average; median is the middle value after sorting.
10. **What is standard deviation?** The square root of variance, expressed in the same unit as the data.
11. **Population variance vs sample variance?** Population variance divides by n; sample variance commonly divides by n−1.
12. **Why pass a vector to a constructor by const reference?** It avoids an unnecessary copy and prevents the constructor from modifying the original vector.

---

*Prepared for Lab VIII revision. Check your TA's preferred conventions and write the required program/output in your lab copy.*
