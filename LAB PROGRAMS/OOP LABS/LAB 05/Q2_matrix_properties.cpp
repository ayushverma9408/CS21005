// Q2: Matrix multiplication and matrix properties
// CS21005 - Object Oriented Programming Laboratory
#include <bits/stdc++.h>
using namespace std;

using Matrix = vector<vector<long long>>;

Matrix multiply(const Matrix& a, const Matrix& b) {
    int r = (int)a.size();
    int k = (int)b.size();
    int c = (int)b[0].size();

    Matrix ans(r, vector<long long>(c, 0));
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            for (int x = 0; x < k; x++)
                ans[i][j] += a[i][x] * b[x][j];

    return ans;
}

Matrix transpose(const Matrix& a) {
    int r = (int)a.size(), c = (int)a[0].size();
    Matrix t(c, vector<long long>(r));
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            t[j][i] = a[i][j];
    return t;
}

Matrix add(const Matrix& a, const Matrix& b) {
    int r = (int)a.size(), c = (int)a[0].size();
    Matrix ans(r, vector<long long>(c));
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            ans[i][j] = a[i][j] + b[i][j];
    return ans;
}

Matrix identity(int n) {
    Matrix id(n, vector<long long>(n, 0));
    for (int i = 0; i < n; i++) id[i][i] = 1;
    return id;
}

bool equalMatrix(const Matrix& a, const Matrix& b) {
    return a == b;
}

void show(string name, const Matrix& a) {
    cout << name << ":\n";
    for (const auto& row : a) {
        for (long long x : row) cout << setw(5) << x;
        cout << '\n';
    }
}

void result(string name, bool ok) {
    cout << name << (ok ? " : YES\n" : " : NO\n");
}

int main() {
    // (a) Idempotent: A^2 = A
    Matrix A1 = {
        { 2, -2, -4},
        {-1,  3,  4},
        { 1, -2, -3}
    };
    Matrix A1sq = multiply(A1, A1);
    cout << "(a) Idempotent check (A^2 = A)\n";
    show("A^2", A1sq);
    result("A is idempotent", equalMatrix(A1sq, A1));

    // (b) Involutory: A^2 = I
    Matrix A2 = {
        {1, 0, 0},
        {0, 0, 1},
        {0, 1, 0}
    };
    Matrix A2sq = multiply(A2, A2);
    cout << "\n(b) Involutory check (A^2 = I)\n";
    show("A^2", A2sq);
    result("A is involutory", equalMatrix(A2sq, identity(3)));

    // (c) Symmetric: A = transpose(A)
    Matrix A3 = {
        {2, 3, 4},
        {3, 5, 6},
        {4, 6, 7}
    };
    cout << "\n(c) Symmetric check (A = A^T)\n";
    show("A^T", transpose(A3));
    result("A is symmetric", equalMatrix(A3, transpose(A3)));

    // (d) Orthogonal: A * A^T = I
    Matrix A4 = {
        { 0, 1, 0},
        {-1, 0, 0},
        { 0, 0, 1}
    };
    Matrix A4t = transpose(A4);
    Matrix A4prod = multiply(A4, A4t);
    cout << "\n(d) Orthogonal check (A * A^T = I)\n";
    show("A * A^T", A4prod);
    result("A is orthogonal", equalMatrix(A4prod, identity(3)));

    // (e) Commutative for the given pair: AB = BA
    Matrix A5 = {
        {1, 2, 0},
        {0, 1, 0},
        {0, 0, 3}
    };
    Matrix B5 = {
        {2, 4, 0},
        {0, 2, 0},
        {0, 0, 5}
    };
    Matrix A5B5 = multiply(A5, B5);
    Matrix B5A5 = multiply(B5, A5);
    cout << "\n(e) Commutativity check (AB = BA)\n";
    show("AB", A5B5);
    show("BA", B5A5);
    result("AB = BA", equalMatrix(A5B5, B5A5));

    // (f) Associative property: A(BC) = (AB)C
    Matrix A6 = {{1, 2}, {3, 4}};
    Matrix B6 = {{2, 0}, {1, 3}};
    Matrix C6 = {{1, 2}, {2, 1}};
    Matrix left6 = multiply(A6, multiply(B6, C6));
    Matrix right6 = multiply(multiply(A6, B6), C6);
    cout << "\n(f) Associativity check (A(BC) = (AB)C)\n";
    show("A(BC)", left6);
    show("(AB)C", right6);
    result("Associative property verified", equalMatrix(left6, right6));

    // (g) Distributive property: A(B + C) = AB + AC
    Matrix A7 = {
        {1, 2, 3},
        {0, 1, 4},
        {2, 0, 1}
    };
    Matrix B7 = {
        {2, 1, 0},
        {1, 3, 2},
        {0, 1, 1}
    };
    Matrix C7 = {
        {1, 0, 2},
        {2, 1, 0},
        {1, 2, 3}
    };
    Matrix left7 = multiply(A7, add(B7, C7));
    Matrix right7 = add(multiply(A7, B7), multiply(A7, C7));
    cout << "\n(g) Distributivity check (A(B + C) = AB + AC)\n";
    show("A(B + C)", left7);
    show("AB + AC", right7);
    result("Distributive property verified", equalMatrix(left7, right7));

    return 0;
}
