# Lab 3 — C Programming: Generic Memory Operations and Function Pointers

**Course:** CS-21005 | **Language:** C (C11)  
**Folder:** `C LABS/LAB 3`

This lab introduces low-level C programming: pointers to `void`, byte-wise memory access, memory library functions, array traversal, and function pointers. *Generic* here means that a function can receive the address of different object types and a size describing how many bytes each object occupies.

## 1. Program index

| Q | File | Main concept |
|---|---|---|
| 1 | `1-COMPARE.C` | Compare object representations using `memcmp()` (with an important limitation for numeric values). |
| 2 | `2-SWAP.C` | Generic swapping using `void *` and `memcpy()`. |
| 3 | `3-MEMCMP.C` | Implement byte-wise memory comparison without library `memcmp()`. |
| 4 | `4-MEMCPY.C` | Implement byte-wise copying without library `memcpy()`. |
| 5 | `5-LARGEST.C` | Find the index of the largest array element (submitted version handles int arrays). |
| 6 | `6-REV-ARR.C` | Reverse an array by swapping each element's bytes. |
| 7 | `7-SEARCH-ARR.C` | Linear search over an array using a comparison helper. |
| 8 | `8-XN-SERIES.C` | Recursive exponentiation by squaring in O(log n) multiplications. |

## 2. Foundation: pointers and memory

### What is a pointer?

A pointer stores the memory address of an object.

```c
int x = 25;
int *p = &x;
```

- `x` stores the value 25.
- `&x` means the address of x.
- `p` stores that address.
- `*p` accesses the value stored at the address.

### What is `void *`?

A `void *` is a generic object pointer. It can hold the address of an object of any data type, but C does not allow us to dereference a `void *` directly because the compiler does not know the pointed-to type or its size.

Convert it to the appropriate pointer type before accessing an object:

```c
void *p = &x;
int *ip = (int *)p;
printf("%d", *ip);
```

### Why pass `size`?

A generic memory function needs to know how many bytes to read, copy or swap. The caller normally supplies `sizeof(int)`, `sizeof(double)`, or `sizeof(array[0])`. Size is measured in bytes, not in array elements.

### Why use `unsigned char *` for raw bytes?

C permits an object's representation to be inspected or copied through a character pointer. `unsigned char` is especially suitable because each byte is treated as a non-negative value.

## 3. Q1 — Compare two values using `memcmp()`

The submitted `comparator()` passes the addresses of two objects and their size to the standard library function:

```c
int comparator(void *p, void *q, int size) {
    return memcmp(p, q, size);
}
```

`memcmp(p, q, size)` compares the first `size` bytes as unsigned bytes:
- Returns 0 if all compared bytes are equal.
- Returns a negative value if the first differing byte in p is smaller.
- Returns a positive value if the first differing byte in p is greater.

**Critical distinction:** `memcmp` compares byte representations, not mathematical values. Using its sign to decide whether one `int` or `double` is numerically larger is not generally correct. It can reliably answer whether the compared bytes are identical; numeric ordering needs a type-aware comparator.

The original file's integer/double greater-than messages should therefore not be interpreted as correct numeric comparison. It also has input-format issues in the character branch. These limitations are documented rather than hidden.

**Complexity:** O(size) worst-case time, O(1) extra space.

## 4. Q2 — Generic swap

The submitted function uses a temporary byte buffer:

```c
void swap(void *a, void *b, int size) {
    char temp[size];
    memcpy(temp, a, size);
    memcpy(a, b, size);
    memcpy(b, temp, size);
}
```

Step by step:
1. Copy the bytes at address a into temp.
2. Copy the bytes at address b into a.
3. Copy the saved bytes from temp into b.

Dry run with integers a=10 and b=25:
- temp receives 10.
- a receives 25.
- b receives 10.

The same byte-copy idea works for any object type when the correct addresses and object size are passed. The original demonstration also swaps fixed-size character arrays.

**Complexity:** O(size) time and O(size) temporary stack space. The variable-length array requires C99-or-later support and may be unsafe for very large sizes.

## 5. Q3 — Implement `memcmp()`

The custom `memcomp()` walks through both memory blocks one byte at a time:

```c
unsigned char *a = p;
unsigned char *b = q;

for (int i = 0; i < size; i++) {
    if (a[i] != b[i])
        return a[i] - b[i];
}
return 0;
```

Dry run for the strings `"cat"` and `"car"` with size 3:
- Byte 0: c equals c.
- Byte 1: a equals a.
- Byte 2: t differs from r.
- Return t-r, which is positive.

This follows the important behavior of `memcmp`: stop at the first different byte.

**Complexity:** O(size) worst-case time; O(1) space.

## 6. Q4 — Implement `memcpy()`

The custom `memcopy(destination, source, size)` copies bytes from source to destination:

```c
char *a = p;
char *b = q;

for (int i = 0; i < size; i++)
    a[i] = b[i];
```

- The first pointer is the destination.
- The second pointer is the source.
- The third argument is the number of bytes.

For strings, the terminating null character `'\0'` must also be copied. A safe string example uses `strlen(source) + 1`, provided the destination has enough capacity.

**Important:** Like standard `memcpy`, this byte-copy routine is not for overlapping source and destination ranges. Use a memmove-style algorithm when overlap must be supported.

**Complexity:** O(size) time; O(1) extra space.

## 7. Q5 — Find the largest element in an array

The submitted `Max()` returns the **index** of the largest element, not the largest value itself.

Logic:
1. Assume index 0 is currently largest.
2. Visit the remaining elements from index 1.
3. If the current element is greater than the element at max, update max.
4. Return max after the loop.

Dry run for [7, 2, 11, 4]:
- Start max=0 (value 7).
- 2 is not greater than 7.
- 11 is greater, so max=2.
- 4 is not greater than 11.
- Return index 2; largest value is 11.

**Complexity:** O(n) time; O(1) space.

**Generic limitation:** Although the function receives `void *array` and `size`, the submitted implementation casts the data to `int *` and compares integers. It is therefore generic in its signature, but not in its comparison behavior. A truly generic maximum function needs a comparator callback and byte-offset access.

## 8. Q6 — Reverse an array generically

The submitted `Reverse()` treats the array as a sequence of bytes. Element i begins at byte offset `i * size`; element n−1−i begins at `(n−1−i) * size`.

For each pair of mirrored elements, it swaps all `size` bytes. This is why the same function can reverse arrays of different element types, assuming each element has the same size and is safely byte-copyable.

Dry run for [4, 8, 12, 16]:
- Swap first and last: [16, 8, 12, 4].
- Swap the two middle elements: [16, 12, 8, 4].
- Stop after n/2 swaps.

**Complexity:** O(n × size) time; O(1) extra space.

## 9. Q7 — Linear search and comparison function

Linear search checks elements one by one until it finds the key.

- Return the index if a match is found.
- Return -1 if the loop ends without a match.

For [5, 9, 2, 7], searching for 2 checks 5, then 9, then 2, and returns index 2.

The submitted `Search()` calculates an element's byte address as:

`(char *)array + i * size`.

This is a common generic-memory technique: convert the base pointer to a byte pointer, then move forward by the size of each element.

**Complexity:** O(n) comparisons; O(1) extra space.

**Generic limitation:** The submitted `compare()` casts both arguments to `int *`, so this implementation searches integer arrays only. A fully generic version should accept a comparator function pointer with a consistent signature.

## 10. Q8 — Calculate xⁿ in O(log n)

The naive method multiplies x by itself n times, taking O(n) multiplications. Exponentiation by squaring reduces the work:

- If n = 0, return 1.
- Calculate t = power(x, n/2) once.
- If n is even, return t × t.
- If n is odd, return x × t × t.

Dry run for 2⁵:
- power(2,5): calculate power(2,2), then return 2 × t × t.
- power(2,2): calculate power(2,1), then return t × t.
- power(2,1): calculate power(2,0)=1, then return 2.
- power(2,2)=4; power(2,5)=2×4×4=32.

**Complexity:** O(log n) multiplications and O(log n) recursion stack. The submitted code uses `long long`, so large results can still overflow. It supports non-negative exponents only; negative exponents need a different return type and explicit handling.

## 11. Important C library functions

| Function | Header | Purpose |
|---|---|---|
| `memcmp(a,b,n)` | `string.h` | Compare n bytes |
| `memcpy(dst,src,n)` | `string.h` | Copy n bytes; ranges must not overlap |
| `memmove(dst,src,n)` | `string.h` | Copy n bytes safely when ranges overlap |
| `memset(p,c,n)` | `string.h` | Set n bytes to a byte value |
| `sizeof(x)` | language operator | Get object/element size in bytes |

## 12. Common mistakes and debugging checklist

1. A `void *` cannot be directly dereferenced; convert it to the correct pointer type first.
2. `size` is in bytes, not number of elements.
3. For element i in a generic array, byte offset is `i * size`.
4. `memcmp` is not a numeric comparator for integers or floating-point values.
5. A copied string needs its null terminator and enough destination capacity.
6. `memcpy` does not support overlapping ranges; `memmove` does.
7. A generic maximum/search operation needs a type-aware comparison callback.
8. For an empty array, maximum has no valid index; validate n > 0.
9. Check input bounds before reading into fixed-size arrays.
10. Integer exponentiation can overflow even when the algorithm is O(log n).

## 13. Viva questions with answers

1. **What is a void pointer?** A generic object pointer that can store an address without specifying the pointed-to type.
2. **Can we dereference a void pointer directly?** No; convert it to an appropriate object pointer type first.
3. **Why is sizeof used in generic functions?** To tell the function how many bytes make up an element.
4. **What does memcmp return?** Zero for equal byte sequences, negative or positive at the first differing byte.
5. **Does memcmp compare integer values?** No, it compares object representations byte by byte.
6. **What is the difference between memcpy and memmove?** memcpy requires non-overlapping ranges; memmove supports overlap.
7. **Why use unsigned char for byte access?** It provides a non-negative view of each byte.
8. **How does generic swap work?** Save one object's bytes, copy the second over the first, then restore the saved bytes.
9. **What does Max return in this program?** The index of the largest element.
10. **What is linear search?** Checking elements sequentially until a match is found or the array ends.
11. **What is a function pointer?** A pointer that stores the address of a function and can be used to call it.
12. **Why does generic search need a comparator?** Different data types need different rules for deciding equality/order.
13. **What is the time complexity of linear search?** O(n).
14. **What is exponentiation by squaring?** Repeatedly halve the exponent and square the partial result.
15. **Why is exponentiation by squaring O(log n)?** The exponent is divided by two at every recursive level.

## 14. Compile and run

Compile one file at a time because every program has its own `main()`.

```bash
gcc -x c -std=c11 -Wall -Wextra 3-MEMCMP.C -o program
./program
```

Use the matching filename for each question. The `-x c` option tells GCC to compile the uppercase `.C` file as C rather than C++. Preserve exact filename capitalization on case-sensitive filesystems.

---

*Goal of Lab 3: understand how C represents objects in memory, how generic byte operations work, and why type-aware comparison requires a comparator function.*
