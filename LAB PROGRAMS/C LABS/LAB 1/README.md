# Lab 1 — C Programming: Functions, Number Theory, Patterns and Recursion

**Course:** CS-21005 | **Language:** C (C11)  
**Folder:** `C LABS/LAB 1`

This lab is a foundation lab. It teaches how to divide a problem into functions, reuse a function to generate a series, use nested loops for patterns, and solve problems recursively.

## 1. Program map

### Part A — Functions and number-based problems

| Question | File(s) | What it teaches |
|---|---|---|
| 1(a)(i) | `1-a-i-pld.c` | Check whether one number is a palindrome using `isPalindrome(n)`. |
| 1(a)(ii) | `1-a-ii-pld.c` | Reuse `isPalindrome(n)` to print the palindrome series from 1 to n. |
| 1(b) | `1-b-fibb.c` | Compute the nth Fibonacci number using recursion. |
| 1(c)(i) | `1-c-i-prime.c` | Check primality using `isPrime(n)`. |
| 1(c)(ii) | `1-c-ii-prime.c` | Reuse `isPrime(n)` to print all primes from 1 to n. |
| 1(d)(i) | `1-d-i-armstrong.c` | Check an Armstrong number using `isArmstrong(n)`. |
| 1(d)(ii) | `1-d-ii-armstrong.c` | Reuse the Armstrong checker to print the series. |
| 1(e)(i) | `1-e-i-perfect.c` | Check a perfect number using `isPerfect(n)`. |
| 1(e)(ii) | `1-e-ii-perfect.c` | Reuse the perfect-number checker to print the series. |
| 1(f)(i) | `1-f-i-strong.c` | Check a strong number using digit factorials. |
| 1(f)(ii) | `1-f-ii-strong.c` | Reuse `isStrong(n)` to print the strong-number series. |
| 1(g) | `1-g-catalan.c` | Generate Catalan numbers using the factorial formula. |
| 1(h) | `1-h-gcd-lcm.c` | Find GCD and LCM of five numbers. |

### Part B — Pattern printing

| File | Pattern / concept |
|---|---|
| `2-a-p1.c` | Consecutive numbers in an increasing triangle. |
| `2-a-p2.c` | Increasing then decreasing number triangle. |
| `2-a-p3.c` | Same consecutive-number triangle as P1; retained as a separate submitted file. |
| `2-a-p4.c` | Symmetric number diamond. |
| `2-a-p5.c` | Pascal's triangle growing and shrinking. |

### Part C — Recursion

| File | Task |
|---|---|
| `3-a-recur.c` | Convert decimal to binary recursively. |
| `3-b-recur.c` | Sum the digits recursively. |
| `3-c-recur.c` | Print a number in reverse order recursively. |
| `3-d-recur.c` | Print an increasing/decreasing pattern using recursion. |
| `fact.c` | Extra recursive factorial implementation. |
| `timecompl.c` | Complexity/loop experiment; see the caution below. |

---

## 2. Core idea: functions and return values

A function is a named block of code that performs one job. It helps us avoid rewriting the same logic.

```c
int isPrime(int n) {
    /* calculate whether n is prime */
    return 1;   /* true */
}
```

- `int` before the function name is its return type.
- `isPrime` is the function name.
- `int n` is the parameter.
- `return 1` means true and `return 0` means false by convention.
- The caller uses the result: `if (isPrime(n))`.

A series function does not need to reimplement the test. It loops through values and calls the checker:

```c
for (int i = 1; i <= n; i++) {
    if (isPrime(i))
        printf("%d ", i);
}
```

This is the key relationship between the (i) and (ii) questions: **write one correct checker, then reuse it.**

## 3. Number problems — concepts, logic and dry runs

### Q1(a): Palindrome number

A number is a palindrome if it reads the same from left to right and right to left. Example: 121, 1331.

**Digit extraction trick**

- `n % 10` gives the last digit.
- `n / 10` removes the last digit (integer division).
- `rev = rev * 10 + digit` appends a digit to the reversed number.

Dry run for 121:

| Current n | Digit = n % 10 | rev after update | n after n / 10 |
|---:|---:|---:|---:|
| 121 | 1 | 1 | 12 |
| 12 | 2 | 12 | 1 |
| 1 | 1 | 121 | 0 |

Compare the reversed number (121) with the original copy (121).

**Complexity:** O(d) time for d digits; O(1) auxiliary space.  
**Watch out:** Preserve the original number before changing it. Negative numbers are not treated as palindromes by this implementation. Reversing very large integers can overflow.

### Q1(b): Fibonacci number

The sequence is 0, 1, 1, 2, 3, 5, 8, 13, ... and follows:

`F(0)=0, F(1)=1, F(n)=F(n-1)+F(n-2)`.

The recursive function stops at the two base cases, then adds the two previous terms.

For F(5):
- F(5) = F(4) + F(3)
- F(4) = 3 and F(3) = 2
- Therefore F(5) = 5.

**Complexity:** Naive recursion takes O(φⁿ) time (commonly bounded by O(2ⁿ)) because it recomputes many terms; recursion stack O(n). The `int` result overflows for sufficiently large n (typically after F(46) on a 32-bit signed int). This version is for learning recursion, not very large Fibonacci indices.

### Q1(c): Prime number

A prime is an integer greater than 1 with exactly two positive divisors: 1 and itself.

Logic:
1. If n <= 1, it is not prime.
2. Try divisors from 2 through n/2 (the current code uses this simple bound).
3. If any divisor divides n exactly (`n % i == 0`), n is composite.
4. If no divisor is found, n is prime.

Dry run for 17: no integer from 2 to 8 divides 17, so it is prime. For 18, 2 divides 18, so the function returns false immediately.

**Complexity:** O(n) time in the current implementation, O(1) space. A more efficient bound is i*i <= n, giving O(√n) time.

### Q1(d): Armstrong number

An Armstrong number (also called a narcissistic number) equals the sum of each digit raised to the number of digits.

Example: 153 has 3 digits:

`1³ + 5³ + 3³ = 1 + 125 + 27 = 153`.

Logic:
1. Count the digits.
2. Extract each digit with `% 10`.
3. Raise that digit to the digit count using repeated multiplication.
4. Add the powers and compare the sum with the original number.

**Complexity:** O(d²) with the current repeated-multiplication power helper (d digits, and each digit power costs O(d)); O(1) space.  
**Important correction:** The original files had an uninitialized `temp` used while counting digits. It must first be assigned `temp = n`; corrected source is committed with this README.

### Q1(e): Perfect number

A positive integer is perfect if the sum of its positive proper divisors (excluding itself) equals the number.

Example: 6 has proper divisors 1, 2, 3 and 1 + 2 + 3 = 6.

The program checks each candidate divisor from 1 through n/2 and adds it when `n % i == 0`.

**Complexity:** O(n) time, O(1) space. The series version tests each number up to the limit, so it is slower than checking just one number.

### Q1(f): Strong number

A strong number equals the sum of the factorials of its digits.

Example: 145 = 1! + 4! + 5! = 1 + 24 + 120.

For each digit:
1. Extract it using `n % 10`.
2. Calculate its factorial.
3. Add the factorial to the sum.
4. Remove the digit using `n /= 10`.

**Complexity:** O(d) time for a fixed digit-factorial helper (digits are 0–9), O(1) space.  
Remember: 0! = 1.

### Q1(g): Catalan numbers

Catalan numbers begin 1, 1, 2, 5, 14, 42, ... . One formula is:

`Cₙ = (2n)! / ((n+1)! × n!)`.

The code calculates factorials and prints Catalan values while they do not exceed the input limit.

**Complexity:** The factorial-based method is expensive and overflows `long long` quickly. It is useful for demonstrating the formula, but it is not a safe way to generate a long Catalan sequence. A recurrence is preferable:
`C₀ = 1`, `Cₙ₊₁ = Cₙ × 2(2n+1)/(n+2)`, with overflow checks.

### Q1(h): GCD and LCM of five numbers

- **GCD** is the greatest positive integer that divides all inputs.
- **LCM** is the smallest positive integer that is a multiple of all inputs.

Euclidean algorithm:
`gcd(a,b)` repeatedly replaces (a,b) with (b, a % b) until b becomes zero.

For multiple numbers, combine pairwise:
`gcd(a,b,c) = gcd(gcd(a,b),c)`.

For two positive numbers:
`lcm(a,b) = (a / gcd(a,b)) × b`.

**Complexity:** Euclid's algorithm is O(log(min(a,b))) per pair; combining five values is a constant number of such calls.  
**Watch out:** The original LCM expression multiplies before dividing and may overflow. Zero inputs need explicit handling; gcd(0,0) and signed inputs need a defined convention.

---

## 4. Pattern printing — how nested loops work

For most patterns:
- The **outer loop** controls the row number.
- The **inner loop(s)** control what appears in that row.
- A newline after each row moves output to the next line.

### P1 / P3: consecutive-number triangle

For row i, print i numbers. Keep one variable `num` outside both loops and increment it after every printed number.

```text
1
2 3
4 5 6
7 8 9 10
11 12 13 14 15
```

Dry run: row 1 prints one number (1); row 2 prints two (2, 3); row 3 prints three (4, 5, 6).

**Complexity:** O(r²) time and O(1) extra space for r rows.

### P2: growing and shrinking triangle

The first outer loop prints rows of lengths 1 through r. The second prints lengths r−1 down to 1. The second loop begins at r−1 to avoid printing the widest row twice.

**Complexity:** O(r²) time, O(1) extra space.

### P4: symmetric diamond

Each row has three parts:
1. Leading spaces to position the row.
2. Increasing values from 1 to i.
3. Decreasing values from i−1 to 1.

The lower half repeats the same logic with decreasing row values.

**Complexity:** O(r²) time, O(1) extra space.

### P5: Pascal's triangle

Each row contains binomial coefficients. A value can be generated from the previous value without calculating factorials:

`next = current × (row - column) / (column + 1)`.

The middle rows are mirrored; the program prints the top half and then the rows in reverse order.

**Complexity:** O(r²) time and O(1) extra space. Integer overflow is possible as row count grows.

---

## 5. Recursion — base case and recursive case

Recursion means a function calls itself with a smaller or simpler input.

Every correct recursive solution needs:
- **Base case:** the condition that stops further calls.
- **Recursive case:** a call that moves toward the base case.

### Q3(a): Decimal to binary

Binary conversion repeatedly divides by 2. The remainder (`n % 2`) is the next binary digit, but remainders are discovered from least significant to most significant. Recursing on `n / 2` first prints them in the correct order.

For 13:
- 13 / 2 = 6 remainder 1
- 6 / 2 = 3 remainder 0
- 3 / 2 = 1 remainder 1
- 1 / 2 = 0 remainder 1
- Printed on return: 1101.

**Complexity:** O(log n) time and O(log n) call-stack space for positive n. The submitted function assumes non-negative input.

### Q3(b): Sum of digits

`sum(n) = n % 10 + sum(n / 10)`, with base case `sum(0)=0`.

For 527: 7 + sum(52) = 7 + 2 + sum(5) = 7 + 2 + 5 = 14.

**Complexity:** O(d) time and O(d) stack space.

### Q3(c): Reverse a number

Print the last digit, then recursively process the remaining prefix. For 527, the print order is 7, then 2, then 5.

**Complexity:** O(d) time and O(d) stack space. The current implementation prints digits rather than returning a reversed integer, and it assumes non-negative input.

### Q3(d): Recursive pattern

The function prints the current row, recursively prints the next larger row, then prints the current row's shorter counterpart while returning. This uses the call stack to create the upper and lower halves.

**Complexity:** O(r²) total printing work and O(r) recursion stack.

### Extra: `fact.c`

Recursive factorial uses:
- Base case: 0! = 1 and 1! = 1.
- Recursive case: n! = n × (n−1)!.

The current `long long` implementation overflows above 20! on common 64-bit systems. Negative input must be rejected before calling the function.

---

## 6. Common C concepts used in this lab

| Syntax / operator | Meaning |
|---|---|
| `% 10` | Extract last decimal digit |
| `/ 10` | Remove last decimal digit using integer division |
| `% divisor` | Remainder; zero means exact divisibility |
| `return 1 / 0` | Common integer convention for true / false |
| `for (i = 1; i <= n; i++)` | Count-controlled loop |
| Nested `for` loops | Rows and columns in patterns |
| Function call | Reuse logic without copying it |
| Base case | Stop condition in recursion |
| `i * i <= n` | Efficient divisor-checking bound |

## 7. Common mistakes and debugging checklist

1. Save the original input before changing it digit by digit.
2. Initialize every variable before reading or using it. In particular, digit counting must start with `temp = n`.
3. For prime checking, 1 is not prime; neither are 0 or negative integers.
4. For a series function, call the checker instead of copying its algorithm.
5. In a pattern, check whether a counter should reset at each row or continue across rows.
6. In recursion, verify that every recursive call moves toward its base case.
7. Check integer limits before using factorial, Catalan, Fibonacci, powers, GCD or LCM.
8. Check `scanf` return values and reject invalid or out-of-range input in production-quality programs.

## 8. Viva questions with short answers

1. **What is a function?** A reusable named block of code that performs a task.
2. **What is a function parameter?** A variable in the function definition that receives an argument.
3. **Why return 1 or 0 from a checker?** It gives the caller a simple true/false result.
4. **What is a palindrome?** A value that reads identically in both directions.
5. **Why preserve a copy of n?** The digit-processing loop changes n until it becomes zero.
6. **Is 1 prime?** No; a prime has exactly two distinct positive divisors.
7. **What is an Armstrong number?** A number equal to the sum of its digits raised to the number of digits.
8. **What is a perfect number?** A number equal to the sum of its positive proper divisors.
9. **What is a strong number?** A number equal to the sum of the factorials of its digits.
10. **What is the base case in recursion?** The stopping condition.
11. **What happens if recursion has no reachable base case?** Calls continue until resources are exhausted.
12. **Why is naive recursive Fibonacci slow?** It recalculates the same Fibonacci values many times.
13. **What does a nested loop do in pattern printing?** The outer loop selects a row; inner loops print its contents.
14. **What is Euclid's algorithm?** Repeatedly replace (a,b) by (b,a mod b) until the remainder is zero.
15. **What is the difference between GCD and LCM?** GCD is the greatest common divisor; LCM is the least common multiple.

## 9. Compile and run

Compile one file at a time because each program has its own `main()`.

```bash
gcc -std=c11 -Wall -Wextra 1-a-i-pld.c -o program
./program
```

For another question, replace the source filename. Enable warnings while learning: they often reveal missing return statements, uninitialized variables and type mismatches.

## 10. Files needing extra caution

- `1-d-i-armstrong.c` and `1-d-ii-armstrong.c`: original digit-counting code used `temp` before initialization; corrected in this update.
- `1-b-fibb.c` and `fact.c`: educational recursive versions with limited integer range.
- `1-g-catalan.c`: factorial arithmetic overflows for modest n; do not treat its output as arbitrary precision.
- `1-h-gcd-lcm.c`: large products can overflow; zero and negative inputs require explicit policy.
- `timecompl.c`: an exploratory loop/complexity file, not a reliable executable example. Its shift expressions can overflow or invoke undefined behavior for certain integer widths/shift counts; study the loop bounds before running it.

---

*Goal of Lab 1: learn to break problems into functions, reuse checkers, control nested loops, and reason about recursion.*
