# Lab 2 — C Programming: Large Numbers and Input Validation

**Course:** CS-21005 | **Department:** CSE, NIT Silchar  
**Semester:** 3rd | **Section:** A | **Date:** 30 July 2026  
**Language:** C (C11)

Lab 2 focuses on two important ideas: representing numbers that are too large for built-in C integer types, and validating user input character by character.

## 1. Program index

| Q | Source file | Main concept |
|---|---|---|
| 1 | `q1-num-englishword.c` | Convert an integer into English words by grouping digits in threes. |
| 2 | `q2-nth-fibonacci.c` | Compute large Fibonacci values using decimal-string addition. |
| 3 | `q3-nth-factorial.c` | Compute large factorials using digit-array/string multiplication. |
| 4 | `q4-floating-point.c` | Validate a simple decimal floating-point representation. |
| 5 | `q5-valid-password.c` | Check password length and character-category rules. |

Compile each file separately because each source contains its own `main()`.

## 2. Q1 — Integer to English words

**Problem:** Convert an integer such as 1234567890 into its English representation.

### Main idea: groups of three digits

Read the number in base-1000 groups:

`1 | 234 | 567 | 890`

Each group is converted separately:
- 1 → One Billion
- 234 → Two Hundred Thirty Four Million
- 567 → Five Hundred Sixty Seven Thousand
- 890 → Eight Hundred Ninety

The program uses three word tables:
- `ones[]`: One through Nineteen.
- `tens[]`: Twenty, Thirty, ..., Ninety.
- `thousands[]`: Thousand, Million and Billion.

### How `convertHundreds()` works

For a group from 1 to 999:
1. If the group is at least 100, print the hundreds digit and "Hundred".
2. Keep the remainder using `num %= 100`.
3. If the remainder is at least 20, print the tens word.
4. Print the remaining units word if non-zero.

### Dry run: 342

- 342 / 100 = 3 → Three Hundred.
- 342 % 100 = 42.
- 42 / 10 = 4 → Forty.
- 42 % 10 = 2 → Two.
- Result: Three Hundred Forty Two.

**Complexity:** For d decimal digits, grouping and conversion takes O(d) time and O(d) output space.

**Limits:** The corrected program accepts values from -999,999,999,999 through 999,999,999,999. Four base-1000 groups are enough for this range, and the scale words extend through Billion. The minimum signed `long` value is a special case because negating it can overflow.

## 3. Q2 — Nth Fibonacci number for large n

The Fibonacci sequence is:

`F(0)=0, F(1)=1, F(n)=F(n-1)+F(n-2)`.

A normal `int` or `long long` cannot store very large Fibonacci values. This program stores each value as a decimal string.

### How string addition works

Suppose we add 587 and 946:
- Start at the rightmost digits: 7 + 6 = 13 → write 3, carry 1.
- Next: 8 + 4 + 1 = 13 → write 3, carry 1.
- Next: 5 + 9 + 1 = 15 → write 5, carry 1.
- Append the final carry.
- Result: 1533.

The helper `add()` reverses copies of the strings, adds matching digits, propagates carry, and reverses the answer back.

### How the Fibonacci table works

The program keeps earlier values in a static table:
- Initially F(0) through F(6) are already present.
- For each next index i, calculate F(i+1) = F(i) + F(i−1).
- Store the new string so future requests can reuse it.

This avoids recalculating all previous Fibonacci terms for every query.

**Complexity:** F(n) has Θ(n) decimal digits. The cumulative digit additions through n take O(n²) digit operations; the stored table uses O(n²) characters up to the configured bound.

**Configured input range:** 0–8194. The table entries have 2000 characters each, and the code explicitly rejects indices outside its supported range. This implementation is intended for the lab's large-number demonstration; it is not an unlimited arbitrary-precision library.

## 4. Q3 — Large factorial

Factorial is the product of all positive integers up to n:

`n! = n × (n−1) × ... × 2 × 1`, and `0! = 1`.

For example, 10! = 3628800. Even 100! is far too large for built-in integer types.

### How string multiplication works

The program treats each decimal digit as a small integer and uses the schoolbook multiplication algorithm:
1. Allocate an integer array for partial products.
2. Multiply each digit of the first number by each digit of the second.
3. Add each partial product to the correct position.
4. Propagate carries.
5. Convert the resulting digits back into a string.

### How factorial is built

Start with 0! = 1 or 1! = 1. Then repeatedly multiply the previous result by the next integer:
- 1! = 1
- 2! = 1 × 2 = 2
- 3! = 2 × 3 = 6
- 4! = 6 × 4 = 24
- 5! = 24 × 5 = 120

The implementation stores values in a static table and computes missing values sequentially.

**Configured range:** 0–3000.  
**Complexity:** The number of decimal digits in n! is Θ(n log n). Schoolbook multiplication of a-digit and b-digit values takes O(ab) digit operations. The cumulative cost grows with the size of the intermediate factorial strings.

## 5. Q4 — Floating-point number validation

The program checks a simple decimal format rather than converting the input into a floating-point variable.

Accepted structure:
- Optional leading plus or minus sign.
- Exactly one decimal point.
- At least one digit.
- No letters or other symbols.

| Input | Expected result | Reason |
|---|---|---|
| `12.5` | Valid | Digits on both sides |
| `-0.75` | Valid | Optional sign and one dot |
| `+.8` | Valid | At least one digit and one dot |
| `8.` | Valid | Has digits and one dot |
| `12` | Invalid | No decimal point |
| `1.2.3` | Invalid | More than one decimal point |
| `.` | Invalid | No digit |
| `abc` | Invalid | Invalid characters |

### Dry run: "-0.75"

- First character is '-', so scanning starts at index 1.
- '0' is a digit → digit flag becomes true.
- '.' increments the decimal-point count to one.
- '7' and '5' are digits.
- Exactly one dot and at least one digit → valid.

**Complexity:** O(n) time, O(1) auxiliary space.  
**Limitation:** Scientific notation such as 1.2e3 is not accepted. The input is read as a token, so spaces terminate it.

## 6. Q5 — Password validation

The program checks all the required conditions:
1. Length between 8 and 16 characters, inclusive.
2. At least one uppercase letter.
3. At least one lowercase letter.
4. At least one digit.
5. At least one special symbol.
6. No spaces.

### Why use flags?

Each flag records whether a category has appeared: `upper`, `lower`, `digit`, `special` and `space`. The program scans the input once and sets the relevant flag. After the loop, it reports every missing rule instead of stopping at the first failure.

### Why use `fgets()`?

Unlike `scanf("%s", pass)`, `fgets()` can read spaces as part of the line. The newline that fgets may store is removed using:

`pass[strcspn(pass, "\n")] = '\0';`

**Complexity:** O(n) time and O(1) auxiliary space.  
**Security note:** This is a classroom validation exercise. Real applications must also securely store passwords and use proper authentication protections. Character-category rules alone do not make a password or account secure.

## 7. Important C concepts

| Concept | Meaning |
|---|---|
| String | Character array terminated by `'\0'` |
| `strlen(s)` | Number of characters before the null terminator |
| `strcpy(dst,src)` | Copy a string, including its terminator |
| `strcat(dst,src)` | Append one string to another; destination needs enough capacity |
| `malloc()` | Dynamically allocate memory |
| `free()` | Release dynamically allocated memory |
| Carry | Extra value passed to the next digit position |
| Static array | Array whose storage persists for the program's lifetime |
| Flag variable | Boolean-like variable recording whether a condition occurred |

## 8. Common mistakes

1. Built-in integer types have fixed limits; a large result needs a different representation.
2. A decimal string must have enough space for every digit plus the terminating null character.
3. Always check that dynamic memory allocation succeeded before using the pointer.
4. Free temporary heap allocations after their contents have been copied.
5. For addition, process digits from right to left and do not forget the final carry.
6. For multiplication, place partial products in the correct digit positions before propagating carries.
7. A decimal validator must reject a second decimal point and a sign anywhere except the beginning.
8. A password checker must remove the newline added by `fgets()` before counting the length.
9. A fixed-size input buffer must be large enough and input must be bounded.
10. Test edge cases such as zero, one, the maximum supported index and invalid characters.

## 9. Viva questions and answers

1. **Why can't int store 100!?** Its value exceeds the fixed range of built-in integer types.
2. **How can C represent a very large integer?** Store its decimal digits in a character array/string and implement arithmetic manually.
3. **What is a carry?** A value passed to the next digit column when a sum or product exceeds the current digit range.
4. **What is the Fibonacci recurrence?** F(n)=F(n−1)+F(n−2), with F(0)=0 and F(1)=1.
5. **Why use a precomputed table?** To reuse earlier results and avoid recalculating them.
6. **What is the value of 0!?** 1.
7. **How does schoolbook multiplication work?** Multiply digit pairs, accumulate partial products by place, then handle carries.
8. **What is a null terminator?** The '\0' character marking the end of a C string.
9. **Why does a floating-point validator use a string?** To inspect the exact characters and enforce the required syntax.
10. **Can 12 be a valid input for this simple decimal validator?** No; the exercise requires one decimal point.
11. **Why use flags in password validation?** To remember whether each required character category was found.
12. **Why use fgets instead of scanf("%s") for a password?** fgets reads spaces too, allowing the program to detect and reject them.

## 10. Compile and run

```bash
gcc -std=c11 -Wall -Wextra q1-num-englishword.c -o q1 && ./q1
gcc -std=c11 -Wall -Wextra q2-nth-fibonacci.c -o q2 && ./q2
gcc -std=c11 -Wall -Wextra q3-nth-factorial.c -o q3 && ./q3
gcc -std=c11 -Wall -Wextra q4-floating-point.c -o q4 && ./q4
gcc -std=c11 -Wall -Wextra q5-valid-password.c -o q5 && ./q5
```

Each file is an independent program with its own `main()`.

---

*Goal of Lab 2: learn how to perform arithmetic on decimal strings when built-in integer types are too small, and how to validate input using character-by-character rules.*
