# Lab 04 — Arrays, Strings, Number Representation and Memory

**Course:** CS21005 — Object Oriented Programming Laboratory  
**Language:** C++17  
**Sheet:** Lab 4 (7 questions)

This folder contains one program per question. Questions 2 and 3 both use the `populate()` helper, but each program is independently compilable.

## Question index

| File | Problem | Main concepts |
|---|---|---|
| `Q1_floating_point_binary.cpp` | Convert floating-point values to binary and binary back to floating point | Integer/fractional parts, positional notation, precision |
| `Q2_mean_variance_stddev.cpp` | Populate an array and calculate mean, variance and standard deviation | Random numbers, arrays, statistics, complexity |
| `Q3_reverse_groups.cpp` | Reverse an array in groups of k using `rev()` | Array traversal, subarray reversal, complexity |
| `Q4_memory_leak_demo.cpp` | Demonstrate a memory leak | Dynamic allocation, memory management |
| `Q5_large_number_addition.cpp` | Add two very large numbers stored as character arrays | Strings, carry propagation, digit arithmetic |
| `Q6_string_operations.cpp` | Implement length, copy, concatenation and comparison without library string functions | Character arrays, null terminator |
| `Q7_reverse_sentence_words.cpp` | Reverse a substring and reverse the word order in a sentence | In-place reversal, two pointers |

## Important implementation notes

- **Q1:** Fractional binary conversion is represented to a configurable number of binary places (12 by default). Some decimal fractions have repeating binary expansions, so the displayed result is a finite approximation.
- **Q2:** Uses population variance: `sum((a[i] - mean)^2) / n`.
- **Q3:** The final group is also reversed even if it contains fewer than k elements. For n = 22 and k = 5, the final pair becomes `22 21`.
- **Q4:** A deliberately small demonstration of an allocation that is not released. Normal programs should release allocated memory or use RAII containers such as `vector`.
- **Q5:** Adds non-negative decimal integers represented as digit strings.
- **Q6:** Does not call `strlen`, `strcpy`, `strcat` or `strcmp`.
- **Q7:** Reverses the complete sentence, then reverses each individual word to obtain the original spelling with reversed word order.

## Compile and run

```bash
g++ -std=c++17 Q1_floating_point_binary.cpp -o q1
./q1
```

Replace the filename for another question.

## Complexity quick revision

| Question | Time complexity | Extra space |
|---|---:|---:|
| Q1 | O(b) fractional steps, plus integer-bit conversion | O(b) for binary representation |
| Q2 | O(n) | O(n) for array; O(1) auxiliary |
| Q3 | O(n) | O(1) auxiliary |
| Q4 | O(1) demonstration | O(1) allocated block |
| Q5 | O(max(m, n)) | O(max(m, n)) result |
| Q6 | O(n) per operation; concatenation O(n + m) | O(1) auxiliary |
| Q7 | O(n) | O(1) auxiliary |

For Q2, the statistical calculations themselves use O(n) time and O(1) auxiliary space, excluding the array. For Q3, every element is reversed once overall, so the total time is O(n).
