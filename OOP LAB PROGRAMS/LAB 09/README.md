# Lab 09 — Function and Operator Overloading

**Course:** CS-21005 — Object-Oriented Programming  
**Department:** CSE, NIT Silchar  
**Semester:** 3rd | **Section:** A  
**Lab date:** 29 October 2026  
**Language:** C++17

This lab practises compile-time polymorphism through function overloading and operator overloading. Each question has a separate source file. The explanations below cover the approach, key C++ concepts, complexity and important edge cases.

## Program index

| Q | File | Main concepts |
|---|---|---|
| 1 | `Q1_area_overloading.cpp` | Function overloading by parameter types/count |
| 2 | `Q2_convert_overloading.cpp` | Function overloading, binary/decimal/hex conversion |
| 3 | `Q3_compute_overloading.cpp` | Function overloading, factorial, sqrt, character and string processing |
| 4 | `Q4_fraction_operators.cpp` | Arithmetic and equality operator overloading |
| 5 | `Q5_operator_overloading.cpp` | Stream, prefix/postfix, subscript, logical and bitwise operators |
| 6 | `Q6_number_addition.cpp` | Member and friend operator overloads, mixed operands |
| 7 | `Q7_complex_operations.cpp` | Arithmetic operators and expression evaluation |
| 8 | `Q8_bank_account_overloading.cpp` | Overloaded deposit, credit/debit operators, validation |

## Compile and run

Compile each file separately because every program contains its own `main()`.

```bash
g++ -std=c++17 Q1_area_overloading.cpp -o q1 && ./q1
g++ -std=c++17 Q2_convert_overloading.cpp -o q2 && ./q2
g++ -std=c++17 Q3_compute_overloading.cpp -o q3 && ./q3
g++ -std=c++17 Q4_fraction_operators.cpp -o q4 && ./q4
g++ -std=c++17 Q5_operator_overloading.cpp -o q5 && ./q5
g++ -std=c++17 Q6_number_addition.cpp -o q6 && ./q6
g++ -std=c++17 Q7_complex_operations.cpp -o q7 && ./q7
g++ -std=c++17 Q8_bank_account_overloading.cpp -o q8 && ./q8
```

---

## Q1. Overload `area()`

### Function signatures

```cpp
double area(int side);                  // square
long long area(int length, int breadth); // rectangle
double area(double radius);             // circle
double area(double base, double height);// triangle
```

C++ selects an overloaded function using its parameter list (number, types and order of parameters), not its return type. The square and circle overloads both take one argument, but `int` and `double` distinguish them. The rectangle and triangle overloads both take two arguments, but their parameter types distinguish them.

**Important ambiguity lesson:** Calling `area(5)` selects the integer overload, while `area(5.0)` selects the double overload. Avoid relying on implicit conversions when the intended shape is not clear.

**Complexity:** O(1) time and O(1) space per calculation.

## Q2. Overload `convert()`

Three overloads perform three conversions:

1. `convert(const string&)`: validates a binary string and accumulates its decimal value using `value = value * 2 + bit`.
2. `convert(const int[], int)`: reads a binary array from left to right, forms its numeric value and formats it in hexadecimal.
3. `convert(int)`: formats a decimal integer in hexadecimal using a string stream.

The hexadecimal output uses uppercase digits. Invalid binary characters are rejected. The array overload also checks that every element is either 0 or 1.

**Complexity:** O(n) for the binary string and binary array conversions; O(1) for decimal integer formatting (for a fixed-width integer).

**Note:** The binary array is interpreted with its first element as the most significant bit. The example limits array length to 62 so the value fits in a signed `long long`.

## Q3. Overload `compute()`

| Parameter | Operation | Return |
|---|---|---|
| `int` | Factorial | `unsigned long long` |
| `double` | Square root | `double` |
| `char` | Check vowel | `bool` |
| `string` | Check palindrome | `bool` |

The factorial implementation accepts 0 through 20 because larger factorials do not fit in `unsigned long long`. Negative square-root inputs are rejected. The palindrome check ignores spaces and punctuation and compares letters without case sensitivity.

**Complexity:** Factorial O(n), square root O(1), vowel check O(1), palindrome check O(n) time and O(n) auxiliary space.

## Q4. Fraction class and operator overloading

A fraction stores numerator and denominator. The constructor calls `reduce()` so each object is kept in canonical form:

- The denominator must not be zero.
- If the denominator is negative, both signs are moved to the numerator.
- Numerator and denominator are divided by their greatest common divisor.

The class overloads `+`, `-`, `*`, `/` and `==`. Since fractions are reduced, equality can compare the stored numerator and denominator directly. Division checks whether the divisor fraction has a zero numerator.

**Example:** `2/-4` is normalized to `-1/2`; `1/2 + 1/3 = 5/6`.

**Complexity:** GCD reduction is O(log(min(|num|, |den|))) under the Euclidean algorithm; each arithmetic operation uses a constant number of integer operations, excluding the cost of reduction.

**Caution:** This introductory implementation uses `long long`; extremely large intermediate products can overflow. A production fraction type would need checked arithmetic or a wider/arbitrary-precision integer type.

## Q5. Operator overloading collection

The `Demo` class stores five integers and demonstrates:

- **`>>` and `<<`:** overloaded as friend functions so input/output can use the stream as the left operand.
- **Prefix `++a`:** increments first and returns the updated object by reference.
- **Postfix `a++`:** uses a dummy `int` parameter, saves the old object, increments the current object and returns the old value.
- **`a[i]`:** returns an integer reference, allowing both reading and assignment.
- **`!a`:** true when all stored values are zero.
- **`a && b`:** true when both objects contain at least one non-zero value.
- **`~a` and `a & b`:** apply bitwise NOT and AND element by element.

**Very important:** An overloaded `&&` is a function call and does not preserve built-in short-circuit evaluation. Both operands are evaluated before the overloaded function is called. Do not overload logical operators if short-circuit behaviour is required.

## Q6. Number addition

The class supports all three required expressions:

- `Number + Number`: member `operator+`.
- `Number + int`: member overload.
- `int + Number`: non-member friend overload, because the left operand is an integer and cannot call a Number member function.

Each overload returns a new `Number`, which makes chained addition such as `a + b + c` work.

## Q7. Complex number operators

For `a + bi` and `c + di`:

- Addition: `(a+c) + (b+d)i`
- Subtraction: `(a-c) + (b-d)i`
- Multiplication: `(ac-bd) + (ad+bc)i`

The overloaded operators return new Complex objects. C++ operator precedence means multiplication is evaluated before addition in `c1 + c2 * c3`; parentheses in the second expression control the grouping.

For the supplied values:
- `c1 + c2*c3 = -27 + 56i`
- `(c1-c2)*(c2+c3) = -34 - 38i`

## Q8. BankAccount

The class stores an account number and balance. Three `deposit()` overloads accept an integer amount, a floating-point amount, or an array of floating-point transaction amounts plus its size.

- Every deposit must be positive and finite.
- The array overload validates every amount before applying the total, so an invalid element rejects the whole batch.
- `account + amount` returns a copy with the amount credited.
- `account - amount` returns a copy with the amount debited, but throws an error if the amount is invalid or exceeds the balance.

The main program assigns the returned account back to the original variable to retain the updated balance.

**Complexity:** Single deposit and account arithmetic are O(1); an array deposit is O(k) for k transactions.

**Design note:** These operators demonstrate the lab requirement. Real banking systems should use integer minor currency units (such as paise) or a decimal type rather than binary floating-point for money.

---

## Important concepts and viva preparation

1. **What is function overloading?** Defining multiple functions with the same name but different parameter lists.
2. **Can functions be overloaded only by changing return type?** No. The parameter list must differ.
3. **What is compile-time polymorphism?** The compiler resolves the appropriate overloaded function/operator during compilation.
4. **Why is `int + Number` a friend/non-member overload?** The left operand is an `int`, so it cannot invoke a member function of `Number`.
5. **Why return a reference from prefix increment?** It returns the already-updated object and avoids an unnecessary copy.
6. **Why does postfix increment take a dummy `int`?** It distinguishes postfix from prefix syntax.
7. **Why are stream operators usually non-member functions?** The left operand is `istream` or `ostream`, not the user-defined class.
8. **What does `operator[]` commonly return?** A reference, so the expression can be used on the left side of assignment.
9. **Can every C++ operator be overloaded?** No. Operators such as `::`, `.`, `.*`, `?:` and `sizeof` cannot be overloaded.
10. **Does overloaded `&&` short-circuit?** No; overloaded logical operators behave as function calls.
11. **Why reduce fractions?** A canonical numerator/denominator representation simplifies display and equality checks.
12. **Why check balance before subtraction?** To prevent an overdraft and a negative balance.

## Common mistakes to avoid

- Trying to overload functions by return type alone.
- Accidentally selecting the wrong overload through implicit conversions.
- Forgetting to validate every bit in a binary input.
- Allowing factorial values beyond the chosen integer type's range.
- Forgetting to normalize a negative fraction denominator.
- Dividing by a zero fraction.
- Returning the old value from prefix increment or the new value from postfix increment.
- Implementing `int + Number` only as a member overload.
- Forgetting complex multiplication's negative `bd` term.
- Assuming overloaded `&&` short-circuits.
- Allowing a withdrawal to make the account balance negative.

---

*Prepared for Lab IX revision. Confirm any instructor-specific conventions and write the required programs/output in your lab copy.*
