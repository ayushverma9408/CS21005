# Lab 04 — Arrays, Strings, Number Representation and Memory

**Course:** CS21005 — Object Oriented Programming Laboratory  
**Language:** C++17  
**Sheet:** Lab 4 (7 questions)

This is a learning guide, not just a code index. For each question, understand the concept, trace the example, then study the corresponding `.cpp` file.

## Question index

| File | Problem | Main concepts |
|---|---|---|
| `Q1_floating_point_binary.cpp` | Decimal floating-point ↔ binary | Base systems, integer/fractional conversion, precision |
| `Q2_mean_variance_stddev.cpp` | Generate an array and calculate statistics | Arrays, random numbers, mean, variance, standard deviation |
| `Q3_reverse_groups.cpp` | Reverse an array in groups of k | Array segments, two pointers, boundary conditions |
| `Q4_memory_leak_demo.cpp` | Demonstrate a memory leak | Pointers, dynamic allocation, memory management |
| `Q5_large_number_addition.cpp` | Add very large numbers | Digit arithmetic, carry propagation |
| `Q6_string_operations.cpp` | Implement string operations manually | Character arrays, null terminator |
| `Q7_reverse_sentence_words.cpp` | Reverse a substring and word order | In-place reversal, two pointers |

---

# Q1. Floating-point number ↔ Binary

### Concept

A number system uses a base. Decimal is base 10 (digits 0–9); binary is base 2 (digits 0 and 1). Each digit's value depends on its position.

For example:

- `1101₂ = 1×2³ + 1×2² + 0×2¹ + 1×2⁰ = 13₁₀`
- `101.101₂ = 1×2² + 0×2¹ + 1×2⁰ + 1×2⁻¹ + 0×2⁻² + 1×2⁻³ = 5.625₁₀`

### Conversion approach

**Decimal integer → binary:** repeatedly divide by 2, note each remainder, then read the remainders from bottom to top.

Example, 13: remainders are 1, 0, 1, 1, so the answer is `1101₂`.

**Decimal fraction → binary:** repeatedly multiply the fractional part by 2. Record the integer part each time and continue with the new fractional part.

Example, 0.625:
- 0.625 × 2 = 1.25 → record 1; continue with 0.25.
- 0.25 × 2 = 0.5 → record 0; continue with 0.5.
- 0.5 × 2 = 1.0 → record 1.
- Therefore, `0.625₁₀ = 0.101₂`.

**Binary → decimal:** multiply each bit by its positional power of 2 and add the results.

### Important note

Some decimal fractions have repeating binary expansions. The program prints a limited number of fractional bits (12 by default), so the result can be an approximation.

### Common mistakes
- Reading integer-conversion remainders in the wrong order.
- Forgetting negative powers of 2 after the binary point.
- Assuming every decimal fraction has a finite binary representation.
- Ignoring the sign of the input.

### Viva
- **Why do computers use binary?** Digital circuits can represent two stable states, interpreted as 0 and 1.
- **Why reverse the remainders?** The first remainder is the least significant bit, which belongs at the right.
- **Is decimal 0.1 exact in binary?** No; its binary expansion repeats.

---

# Q2. Mean, Variance and Standard Deviation

### Concept

An array stores multiple values of the same type under one name. A loop lets us process each element. The `populate()` function fills the array with random integers within the specified minimum and maximum.

Statistics describe a data set:

- **Mean:** the average value.
- **Variance:** how spread out the values are around the mean.
- **Standard deviation:** the square root of variance; it describes spread in the original unit.

For n values:

`Mean = Σa[i] / n`

`Population variance = Σ(a[i] - Mean)² / n`

`Standard deviation = √Variance`

### Approach

1. Generate the array using `populate()`.
2. Traverse it to calculate the sum and then the mean.
3. Traverse it again to add the squared difference of each element from the mean.
4. Divide that total by n to get population variance.
5. Take the square root to get standard deviation.

### Dry run

For values `2, 4, 6`:

- Mean = (2 + 4 + 6) / 3 = 4.
- Squared differences = 4 + 0 + 4 = 8.
- Population variance = 8/3 ≈ 2.667.
- Standard deviation = √(8/3) ≈ 1.633.

### Complexity

Filling, summing and calculating variance each take O(n). A fixed number of linear passes is still O(n). Array storage is O(n); calculation variables use O(1) auxiliary space.

### Common mistakes
- Dividing by n−1 instead of n. This question uses population variance.
- Forgetting to square the differences.
- Using integer division and losing decimal precision.
- Not checking that n is positive and min ≤ max.

### Viva
- **Mean vs standard deviation?** Mean gives the centre; standard deviation measures spread.
- **Why square deviations?** So positive and negative differences do not cancel.
- **Why is three passes O(n)?** Big-O ignores constant factors, so O(3n) becomes O(n).

---

# Q3. Reverse an Array in Groups of k

### Concept

A segment is a continuous part of an array. To reverse a segment, use two indices: one at its beginning and one at its end. Swap those elements, move both indices inward, and stop when they meet or cross.

For example, reversing indices 1 through 3 in `[10, 20, 30, 40, 50]` gives `[10, 40, 30, 20, 50]`.

### Approach

The function `rev(arr, n, i, j)` reverses the inclusive range i through j. For group reversal, process the array in blocks of k. The final group's end must be capped at index n−1.

Example, n = 12 and k = 5:

Before: `[1 2 3 4 5] [6 7 8 9 10] [11 12]`  
After: `[5 4 3 2 1] [10 9 8 7 6] [12 11]`

The last incomplete group is reversed too.

### Complexity

Every element is reversed once overall: O(n) time. Only two indices and a temporary variable are needed: O(1) auxiliary space.

### Common mistakes
- Using `i + k` instead of `i + k - 1` for an inclusive end index.
- Accessing index n, which is outside the array.
- Forgetting the final incomplete group.
- Reversing the whole array rather than each group.

### Viva
- **Why two pointers?** They swap elements from opposite ends while moving inward.
- **What if k > n?** The whole array is one group and is reversed.
- **Auxiliary space?** O(1), because only a fixed number of variables are used.

---

# Q4. Demonstration of a Memory Leak

### Concept

Dynamic memory is requested while a program runs. In C++, `new` allocates memory and returns its address.

`int *p = new int[5];`

This allocates space for five integers. A **memory leak** occurs when allocated memory is no longer properly reachable or useful, but the program has not released it.

For an array allocated with `new[]`, use the matching `delete[]`:

```cpp
int *p = new int[5];
// Use the allocated array.
delete[] p;
p = nullptr;
```

The lab program intentionally omits the release to demonstrate the concept. Keep such a demonstration small and standalone.

### Safer modern C++

Prefer RAII containers such as `vector<int> a(5);`. The vector manages its memory and releases it automatically when it goes out of scope.

### Common mistakes
- Using `delete` instead of `delete[]` for an array allocated with `new[]`.
- Deleting the same memory more than once.
- Using a pointer after its memory has been released.
- Losing the only pointer to allocated memory before freeing it.

### Viva
- **What is dynamic allocation?** Requesting memory during program execution.
- **What is a memory leak?** Allocated memory that is no longer properly usable but has not been released.
- **What is RAII?** Managing a resource through an object's lifetime so cleanup happens automatically.
- **Why `delete[]`?** It is the matching release operation for `new[]`.

---

# Q5. Addition of Very Large Numbers

### Concept

Built-in integer types have fixed limits. A number with more digits than the type can hold may overflow. We can instead store the digits as characters and perform addition manually, just as on paper.

### Approach: right to left

For each digit position:
1. Take a digit from each number if available; otherwise use zero.
2. Add both digits and the previous carry.
3. Store `sum % 10` as the current result digit.
4. Set the next carry to `sum / 10`.
5. Continue until both inputs and the carry are exhausted.
6. Reverse the collected result digits before displaying them.

Example:

```
   789
 + 456
 -----
  1245
```

- 9 + 6 = 15: write 5, carry 1.
- 8 + 5 + 1 = 14: write 4, carry 1.
- 7 + 4 + 1 = 12: write 2, carry 1.
- Write the remaining carry 1.

### Complexity

For input lengths m and n, at most max(m,n) digit positions are processed: O(max(m,n)) time. The result requires O(max(m,n)) space.

### Common mistakes
- Forgetting to add the previous carry.
- Stopping when the shorter input ends.
- Forgetting the final carry.
- Printing result digits in reverse order.
- Not validating that input characters are digits.

### Viva
- **Why not use `long long`?** The number may exceed its representable range.
- **What is carry?** A value passed to the next decimal position when a digit sum is at least 10.
- **Why reverse the result?** Addition starts at the least significant digit, so digits are collected backwards.

**Implementation note:** The current source uses digit strings (`std::string`) rather than fixed C-style `char[]` buffers. If the evaluator requires character arrays specifically, the same algorithm can be implemented with `char[]`.

---

# Q6. String Operations Without Library Functions

### Concept

A C-style string is a character array ending with the null terminator `'\\0'`. For example, `CAT` is stored as `['C', 'A', 'T', '\\0']`. The terminator marks the end; it is not the character `'0'`.

### Four operations

- **Length:** count characters until `'\\0'`; do not count the terminator.
- **Copy:** copy every character from source to destination, including the terminator.
- **Concatenation:** move to the end of the destination, then copy the source including its terminator.
- **Comparison:** compare corresponding characters from left to right. The first differing character determines the ordering. If one string ends first after a common prefix, it is the shorter string.

Example: if `a = "CODE"` and `b = "LAB"`, then length(a) is 4 and concatenating b to a gives `"CODELAB"`.

### Complexity

Length, copy and comparison take O(n) for a string of length n. Concatenating lengths n and m takes O(n+m). Auxiliary space is O(1), but destination arrays must have enough capacity.

### Common mistakes
- Forgetting to copy the null terminator.
- Writing beyond the destination array's capacity.
- Confusing `'\\0'` with `'0'`.
- Comparing only string lengths instead of characters.
- Calling library functions when the question asks for manual implementation.

### Viva
- **What is the null terminator?** The special character `'\\0'` marking the end of a C-style string.
- **Is it included in string length?** No.
- **Why must the destination be large enough?** It must hold all characters plus the final terminator.

---

# Q7. Reverse a Substring and Reverse Word Order

### Concept

A substring is a continuous part of a string. Reversing indices 1 through 3 in `ABCDE` gives `ADCBE`. The same two-pointer swapping technique used for arrays works for strings.

### Reverse the word order

A useful two-stage technique reverses word order without changing the spelling of each word.

Input: `practice makes perfect`

1. Reverse the complete sentence: `tcefrep sekam ecitcarp`.
2. Reverse each word separately: `perfect makes practice`.

The first step reverses both word order and each word's spelling. The second step restores each word's spelling while keeping the reversed word order.

### Complexity

Each character is processed a constant number of times: O(n) time. Reversal is in-place and uses O(1) auxiliary space, excluding the string's own storage.

### Common mistakes
- Using an index equal to the string length (outside the valid range).
- Forgetting that the end index is inclusive.
- Reversing the sentence but not reversing each word afterward.
- Mishandling spaces or word boundaries.

### Viva
- **What is in-place reversal?** Modifying the given string directly using only a constant amount of extra memory.
- **Why reverse each word after reversing the sentence?** To restore each word's spelling without changing the new word order.
- **What is the two-pointer technique?** Starting with two indices, often at opposite ends, and moving them inward.

---

# Compile and Run

Compile one question at a time:

```bash
g++ -std=c++17 Q1_floating_point_binary.cpp -o q1
./q1
```

Replace the filename and executable name for another question. On Windows, run the generated executable as `q1.exe`.

# Complexity Quick Revision

| Question | Time complexity | Extra space |
|---|---:|---:|
| Q1 | Depends on integer bits and chosen fractional bits | O(b) for binary representation |
| Q2 | O(n) | O(n) array; O(1) auxiliary |
| Q3 | O(n) | O(1) auxiliary |
| Q4 | O(1) demonstration | O(1) allocated block |
| Q5 | O(max(m,n)) | O(max(m,n)) result |
| Q6 | O(n) per single-string operation; O(n+m) concatenation | O(1) auxiliary |
| Q7 | O(n) | O(1) auxiliary |

**Remember:** Big-O describes growth as input size increases and ignores constant factors. Three full array traversals still take O(n) time.

## Lab revision checklist

- [ ] I can explain the concept before explaining the code.
- [ ] I can trace an example by hand.
- [ ] I understand the purpose of each important function.
- [ ] I can derive the time and space complexity.
- [ ] I can identify boundary cases and common mistakes.
- [ ] I can answer the viva questions instead of memorising only the code.
