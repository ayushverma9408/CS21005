# Lab 05 — Matrix Operations

**Course:** CS21005 — Object Oriented Programming Laboratory  
**Semester:** 3rd B.Tech. | **Language:** C++17  
**Sheet date:** 20 August 2026

This guide is designed for a reader learning matrix operations for the first time. Read the concept and dry run, then open the matching source file. Each source file is a separate program.

## Files

| File | Covers |
|---|---|
| `Q1_matrix_regions.cpp` | Principal/secondary diagonals and four triangular regions |
| `Q2_matrix_properties.cpp` | Matrix multiplication and properties (a)–(g) |
| `Q3_fibonacci_matrix_exponentiation.cpp` | nth Fibonacci number using fast matrix exponentiation |

---

# Before starting: What is a matrix?

A matrix is a rectangular arrangement of values in rows and columns. If it has m rows and n columns, its order is m × n.

In C++ we can represent it using a two-dimensional array or a vector of vectors. The element in row i and column j is written as `A[i][j]`. In C++, indexing starts from zero.

```
A =  1  2  3
     4  5  6
     7  8  9
```

The centre element is `A[1][1]`, not `A[2][2]`.

# Q1. Diagonals and Triangular Regions

## 1. Principal diagonal

The principal (main) diagonal runs from the top-left corner to the bottom-right corner. Its elements satisfy `i == j`.

For the example matrix, the principal diagonal is **1, 5, 9**. For a rectangular matrix, it contains `min(m,n)` elements.

## 2. Secondary diagonal

The secondary (anti-) diagonal runs from the top-right corner to the bottom-left corner. For a matrix with n columns, its elements satisfy `i + j == n - 1`.

For the 3 × 3 example, it is **3, 5, 7**. For a rectangular matrix, only positions satisfying the condition and lying within the row and column bounds are displayed.

## 3. Four triangular regions

The names of these four regions can be confusing, so this program explicitly uses the following convention. A dot means that the element is outside the selected region; diagonal boundary elements are included.

| Region | Index condition | Meaning |
|---|---|---|
| Left-upper | `i + j <= n - 1` | On/above the secondary diagonal |
| Right-upper | `i <= j` | On/above the principal diagonal |
| Left-lower | `i >= j` | On/below the principal diagonal |
| Right-lower | `i + j >= n - 1` | On/below the secondary diagonal |

These regions overlap on their diagonal boundaries. This is intentional. If your TA uses a different convention for the four names, follow the convention specified in class.

## 4. How the nested loops work

The outer loop selects a row. The inner loop visits every column in that row. At each position, the program checks the relevant index condition and either prints the matrix value or a dot.

### Dry run: principal diagonal

For a 3 × 3 matrix, the matching pairs are (0,0), (1,1), and (2,2). The program prints A[0][0], A[1][1], and A[2][2].

### Complexity

Reading the matrix takes O(mn). Each region display scans the matrix, also O(mn). A fixed number of scans remains O(mn) time. The matrix itself uses O(mn) storage.

### Common mistakes

- Using `i + j == n` instead of `n - 1` for the secondary diagonal.
- Forgetting zero-based indexing.
- Assuming a rectangular matrix has exactly n diagonal elements.
- Confusing the principal and secondary diagonals.
- Forgetting that the selected regions include diagonal boundaries under this convention.

### Viva questions

**Q: What is the order of a matrix?**  
A: Number of rows × number of columns.

**Q: What is the condition for a principal diagonal element?**  
A: `i == j`.

**Q: What is the condition for a secondary diagonal element?**  
A: `i + j == n - 1`, where n is the number of columns.

**Q: Why does indexing start at zero in C++?**  
A: Array indexing is offset-based: the first element is at offset zero from the start.

---

# Q2. Matrix Multiplication and Matrix Properties

## 1. Matrix multiplication

Two matrices can be multiplied only when the number of columns of the first matrix equals the number of rows of the second matrix.

If A is r × k and B is k × c, then AB is r × c.

Each result element is calculated by multiplying one row of A with one column of B and adding the products:

`C[i][j] = Σ A[i][k] × B[k][j]`

### Small dry run

Let:

```
A =  1  2       B =  5  6
     3  4           7  8
```

Then:
- C[0][0] = 1×5 + 2×7 = 19
- C[0][1] = 1×6 + 2×8 = 22
- C[1][0] = 3×5 + 4×7 = 43
- C[1][1] = 3×6 + 4×8 = 50

So:

```
AB = 19  22
     43  50
```

The three nested loops in `multiply()` correspond to output row, output column and the running inner product.

## 2. Identity matrix

An identity matrix is a square matrix with 1 on its principal diagonal and 0 everywhere else.

```
I = 1 0 0
    0 1 0
    0 0 1
```

For a compatible square matrix A: `AI = IA = A`. It plays a role similar to the number 1 in ordinary multiplication.

## 3. Transpose

The transpose of A, written Aᵀ, is formed by interchanging rows and columns: `Aᵀ[j][i] = A[i][j]`.

```
A   = 1 2 3       A^T = 1 4
      4 5 6             2 5
                        3 6
```

## 4. Properties in the lab sheet

### (a) Idempotent matrix

A square matrix is idempotent if `A² = A`. Multiply A by itself and compare every element of A² with the corresponding element of A.

**Memory trick:** idempotent means applying the matrix multiplication to itself leaves it unchanged.

### (b) Involutory matrix

A square matrix is involutory if `A² = I`. Its square is the identity matrix.

**Memory trick:** involutory means the matrix undoes itself when applied twice.

### (c) Symmetric matrix

A square matrix is symmetric if `A = Aᵀ`. Equivalently, `A[i][j] == A[j][i]` for every valid i and j. Values mirror across the principal diagonal.

### (d) Orthogonal matrix

A square matrix is orthogonal if `A × Aᵀ = I`. Its transpose is also its inverse. The program transposes A, multiplies A by Aᵀ and checks whether the result is the identity matrix.

### (e) Commutativity for two matrices

For the given pair, check `AB = BA`.

Matrix multiplication is **not commutative in general**. This program checks whether the particular supplied A and B commute; it does not claim that all matrices do.

### (f) Associative property

For compatible matrices: `A(BC) = (AB)C`.

The order of grouping changes, but the order of the matrices does not. Both sides are calculated separately and compared.

### (g) Distributive property

For compatible matrices: `A(B + C) = AB + AC`.

First calculate B+C and multiply by A. Separately calculate AB and AC, add them, and compare the two results.

## 5. Why use a common multiplication function?

The same `multiply()` function is reused for squares, products, orthogonality, commutativity, associativity and distributivity. This avoids rewriting the three nested loops and reduces the chance of inconsistent logic.

The helper functions in the source file are:
- `multiply(A, B)`: matrix product.
- `transpose(A)`: swaps rows and columns.
- `add(A, B)`: element-wise addition.
- `identity(n)`: creates an n × n identity matrix.
- `equalMatrix(A, B)`: checks whether corresponding elements match.
- `show(name, A)`: prints a matrix.

## 6. Complexity

For an r × k matrix multiplied by a k × c matrix, the standard three-loop algorithm takes O(rkc) time and the result uses O(rc) space.

For two n × n matrices, this becomes O(n³) time and O(n²) result storage. Transpose and matrix addition each take O(rc) time for an r × c matrix. Equality checking also takes O(rc).

### Common mistakes

- Multiplying matrices when the inner dimensions do not match.
- Using element-wise multiplication instead of row-by-column multiplication.
- Confusing Aᵀ with A⁻¹.
- Assuming AB = BA for all matrices.
- Checking only one element instead of comparing the complete matrices.
- Using the wrong order in orthogonality: the sheet asks for AAᵀ = I.
- Forgetting that identity matrices must be square.

### Viva questions

**Q: When is AB defined?**  
A: When columns(A) = rows(B).

**Q: If A is 2 × 3 and B is 3 × 4, what is the order of AB?**  
A: 2 × 4.

**Q: Is matrix multiplication commutative?**  
A: No, not in general. Particular pairs may satisfy AB = BA.

**Q: What is the identity matrix?**  
A: A square matrix with ones on the main diagonal and zeros elsewhere.

**Q: What is the transpose?**  
A: A matrix obtained by interchanging rows and columns.

**Q: What is the relation between an orthogonal matrix and its inverse?**  
A: For an orthogonal matrix, A⁻¹ = Aᵀ.

**Q: Why compare the complete result matrices?**  
A: A matrix equality is true only if every corresponding element is equal.

---

# Q3. nth Fibonacci Number Using Matrix Exponentiation

## 1. Fibonacci sequence

The Fibonacci sequence is defined as:
- F(0) = 0
- F(1) = 1
- F(n) = F(n−1) + F(n−2), for n ≥ 2

The first few terms are: `0, 1, 1, 2, 3, 5, 8, 13, 21, ...`.

A simple recursive or iterative program calculates terms one by one. The lab asks us to use a matrix relation instead.

## 2. The matrix relation

Define:

```
       1 1
M   =  1 0
```

The important identity is:

```
          F(n+1)  F(n)
M^n   =   F(n)    F(n-1)
```

Therefore, for n ≥ 1, the nth Fibonacci number is the element at row 0, column 1 of Mⁿ: `F(n) = (Mⁿ)[0][1]`.

For n = 0, the identity matrix is M⁰ and F(0) = 0.

## 3. Why exponentiation by squaring?

Calculating M × M × M ... n times would take O(n) matrix multiplications.

Exponentiation by squaring uses:
- If n is even: `Mⁿ = (M^(n/2)) × (M^(n/2))`
- If n is odd: `Mⁿ = M × M^(n−1)`

At each iteration, the exponent is divided by 2. Thus the number of iterations grows logarithmically.

The program uses binary exponentiation:
1. Start with the identity matrix as the answer.
2. If the current exponent is odd, multiply the answer by the current base.
3. Square the base.
4. Divide the exponent by 2.
5. Continue until the exponent becomes zero.

## 4. Dry run for n = 5

`M⁵ = [[8, 5], [5, 3]]`.

The element at row 0, column 1 is 5. Therefore, `F(5) = 5`.

## 5. Complexity

Each matrix multiplication here is 2 × 2, so it takes a constant number of arithmetic operations: O(1). Binary exponentiation performs O(log n) multiplications, so total time is O(log n). The program stores only a fixed number of 2 × 2 matrices: O(1) auxiliary space.

## 6. Integer range

The program uses `unsigned long long` and accepts n from 0 to 92. This is a fixed-width integer type; larger Fibonacci values require a big-integer approach to avoid overflow.

### Common mistakes

- Returning the top-left matrix element instead of row 0, column 1.
- Forgetting that F(0) = 0.
- Starting the answer matrix with zeros instead of the identity matrix.
- Squaring the base or updating the exponent in the wrong order.
- Ignoring integer overflow for large n.

### Viva questions

**Q: What are the first two Fibonacci values?**  
A: F(0)=0 and F(1)=1.

**Q: Which matrix is used?**  
A: The 2 × 2 matrix [[1,1],[1,0]].

**Q: Which element of Mⁿ gives F(n)?**  
A: The element at row 0, column 1.

**Q: What is exponentiation by squaring?**  
A: A method that repeatedly halves the exponent and squares the base, reducing the number of multiplications to O(log n).

**Q: Why is the answer initialized to the identity matrix?**  
A: The identity matrix is the multiplicative identity, so it does not change the result when multiplied by the base.

---

# Compile and Run

Compile each question separately:

```bash
g++ -std=c++17 Q1_matrix_regions.cpp -o q1
./q1

g++ -std=c++17 Q2_matrix_properties.cpp -o q2
./q2

g++ -std=c++17 Q3_fibonacci_matrix_exponentiation.cpp -o q3
./q3
```

On Windows, run the generated executables as `q1.exe`, `q2.exe` and `q3.exe`.

# Quick Revision Table

| Topic | Key condition / formula |
|---|---|
| Principal diagonal | `i == j` |
| Secondary diagonal | `i + j == n - 1` |
| Matrix multiplication | columns(A) = rows(B) |
| Product element | `C[i][j] = Σ A[i][k] * B[k][j]` |
| Identity matrix | 1 on main diagonal, 0 elsewhere |
| Transpose | `Aᵀ[j][i] = A[i][j]` |
| Idempotent | `A² = A` |
| Involutory | `A² = I` |
| Symmetric | `A = Aᵀ` |
| Orthogonal | `AAᵀ = I` |
| Commutative pair | `AB = BA` |
| Associative | `A(BC) = (AB)C` |
| Distributive | `A(B+C) = AB+AC` |
| Fibonacci | `M = [[1,1],[1,0]]`, F(n) = (Mⁿ)[0][1] for n ≥ 1 |
| Fast matrix power | O(log n) multiplications |

## Lab readiness checklist

- [ ] I can explain both diagonal index conditions.
- [ ] I can explain the four region conditions used in Q1.
- [ ] I can multiply two small matrices by hand.
- [ ] I know when matrix multiplication is dimensionally valid.
- [ ] I can define all seven matrix properties in Q2.
- [ ] I understand why matrix multiplication is not commutative in general.
- [ ] I can explain the Fibonacci matrix relation and fast exponentiation.
- [ ] I can derive the time and space complexities.
