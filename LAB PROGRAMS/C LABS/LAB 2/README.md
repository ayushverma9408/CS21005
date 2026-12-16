# Lab II — C Programming

**Course:** CS-21005 | **Department:** CSE, NIT Silchar
**Semester:** 3rd | **Section:** A | **Date:** 30 July 2026
**Language:** C

This folder contains the five standalone C programs from Lab II. Compile each source file separately.

## Program index

| Q | Source file | Topic |
|---|---|---|
| 1 | `q1-num-englishword.c` | Integer to English words |
| 2 | `q2-nth-fibonacci.c` | Large Fibonacci using decimal-string addition |
| 3 | `q3-nth-factorial.c` | Large factorial using digit-array multiplication |
| 4 | `q4-floating-point.c` | Floating-point string validation |
| 5 | `q5-valid-password.c` | Password rule validation |

## Compile and run

```bash
gcc -std=c11 -Wall -Wextra q1-num-englishword.c -o q1 && ./q1
gcc -std=c11 -Wall -Wextra q2-nth-fibonacci.c -o q2 && ./q2
gcc -std=c11 -Wall -Wextra q3-nth-factorial.c -o q3 && ./q3
gcc -std=c11 -Wall -Wextra q4-floating-point.c -o q4 && ./q4
gcc -std=c11 -Wall -Wextra q5-valid-password.c -o q5 && ./q5
```

---

## Q1. Integer to English words

**Idea:** Split the integer into groups of three digits. Convert each group (1–999) using the words for 1–19 and the tens, then append its scale: Thousand, Million or Billion.

Example:
```text
Input: 1234567890
Output: One Billion Two Hundred Thirty Four Million Five Hundred
        Sixty Seven Thousand Eight Hundred Ninety
```

`convertHundreds()` converts one three-digit group. `numberToWords()` separates the number into base-1000 groups and combines the words.

**Complexity:** O(d) time, where d is the number of decimal digits; O(d) output space.

**Implementation limit:** The current implementation uses a four-element group array and scale names through Billion. It is intended for values in the supported `long` range up to the billions. Negating the minimum signed integer is a special overflow edge case.

## Q2. Nth Fibonacci number for large n

Built-in integer types overflow for large Fibonacci values, so this program stores the values as decimal strings.

```text
F(0) = 0
F(1) = 1
F(n) = F(n-1) + F(n-2)
```

`add()` performs digit-by-digit addition from right to left and propagates carry. `fib()` stores previously computed terms.

Example: F(10) = 55.

**Complexity:** F(n) has Θ(n) digits. Adding all terms up to n takes O(n²) digit operations overall. The precomputed table uses O(n²) characters up to its configured limit.

**Configured range:** n = 0 to 8194. Each table entry has 1000 character slots, sufficient for the stated n = 3000 example. The addition helper allocates operand buffers using their respective lengths; temporary results are freed after copying.

## Q3. Large factorial

A built-in integer cannot hold values such as 100!, so the result is stored as a decimal string.

```text
n! = 1 × 2 × 3 × ... × n
0! = 1
```

`multiply()` multiplies two decimal strings using schoolbook digit multiplication, accumulates partial products, propagates carries and returns a new string. `fact()` repeatedly multiplies the previous factorial by the next integer.

Example: 10! = 3628800.

**Configured range:** 0 to 3000. The static table is sized for the decimal digits of values up to 3000!.

**Complexity:** There are n multiplications; the number of digits grows as Θ(n log n). Schoolbook multiplication takes O(a×b) digit operations for operands with a and b digits.

## Q4. Floating-point string validation

The validator checks for an optional leading `+` or `-`, exactly one decimal point, at least one digit, and no other characters.

| Input | Result |
|---|---|
| `12.5` | Valid |
| `-0.75` | Valid |
| `+.8` | Valid |
| `8.` | Valid |
| `12` | Invalid — no decimal point |
| `1.2.3` | Invalid |
| `abc` | Invalid |
| `.` | Invalid — no digit |

Scientific notation such as `1.2e3` is not accepted; this program checks the simple decimal format requested in the lab.

**Complexity:** O(n) time and O(1) auxiliary space.

## Q5. Password validation

The program checks every rule independently and reports all violations:

1. Length between 8 and 16 characters, inclusive.
2. At least one uppercase letter.
3. At least one lowercase letter.
4. At least one digit.
5. At least one special character.
6. No spaces.

`fgets()` reads the complete line, including spaces, unlike a simple `%s` input. The newline at the end is removed before validation.

**Complexity:** O(n) time and O(1) auxiliary space.

**Security note:** This is a classroom rule-checking exercise. Real systems also need secure password storage and authentication controls; checking character categories alone does not make an account secure.

---

## Viva revision

1. **Why use strings for large Fibonacci numbers and factorials?** Built-in integer types have fixed ranges and overflow.
2. **What is carry in addition?** The digit passed to the next place when a column sum is at least 10.
3. **What is the Fibonacci recurrence?** F(n) = F(n−1) + F(n−2), with F(0)=0 and F(1)=1.
4. **Why is iterative Fibonacci better than naive recursion?** It avoids repeatedly solving the same subproblems.
5. **How does large-number multiplication work?** Multiply digit pairs, accumulate by place value, then propagate carries.
6. **What is 0 factorial?** 0! = 1 by definition.
7. **Why validate a floating-point value as a string?** It permits explicit checks of sign, decimal point, digits and invalid characters.
8. **Why must a decimal validator require a digit?** To reject a lone decimal point.
9. **Why use `fgets()` for a password?** It reads spaces as part of the input line.
10. **Why check all password rules in one pass?** One traversal can record whether every required character category occurs.

## Notes

- Each source file has its own `main()` and must be compiled separately.
- Q2 and Q3 use decimal strings for arbitrary-precision arithmetic within configured limits.
- Q4 validates a simple decimal notation, not every format accepted by `strtod()`.
- These are C programs; newer OOP labs in this repository use C++.