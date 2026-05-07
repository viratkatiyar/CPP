/*
===============================================================================
  TOPIC 31: PATTERN PRINTING IN C++
  31_Pattern_Printing/pattern_printing.cpp
===============================================================================

  COVERS (Basics → Hardest):
  ─ BASIC:    Right/Left/Pyramid triangle stars, number triangles
  ─ MEDIUM:   Floyd's triangle, Pascal's triangle, Diamond, Hollow shapes
  ─ HARD:     Spiral matrix, Zig-zag, Butterfly, Sandglass, Number pyramids
  ─ FAANG:    Spiral order, Matrix rotation, Wave print, Boundary traversal

  THEORY — HOW TO APPROACH ANY PATTERN:
  ──────────────────────────────────────
  Step 1: Count rows (outer loop = row index i, 1..N)
  Step 2: Count columns (inner loops — spaces + chars)
  Step 3: Find the CHARACTER formula at (row i, col j)
  Step 4: Find the SPACE formula (leading, middle, trailing)

  GOLDEN RULES:
  • Total cols = leading_spaces + printed_chars = constant (for symmetric shapes)
  • Stars per row for pyramid: 2*i - 1   (row 1=1, 2=3, 3=5...)
  • Spaces before for pyramid: N - i
  • Print row-by-row; NEVER try to place chars randomly

===============================================================================
*/

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <cmath>
#include <algorithm>
using namespace std;

// ─────────────────────────────────────────────
//  ★ BASIC PATTERNS
// ─────────────────────────────────────────────

// 1. Right-angle Triangle (Stars)
//  *
//  **
//  ***
void rightTriangle(int n) {
    cout << "1. Right Triangle (" << n << " rows):\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) cout << "* ";
        cout << "\n";
    }
}

// 2. Inverted Right Triangle
//  ****
//  ***
//  **
//  *
void invertedRightTriangle(int n) {
    cout << "\n2. Inverted Right Triangle:\n";
    for (int i = n; i >= 1; i--) {
        for (int j = 1; j <= i; j++) cout << "* ";
        cout << "\n";
    }
}

// 3. Number Triangle
//  1
//  1 2
//  1 2 3
void numberTriangle(int n) {
    cout << "\n3. Number Triangle:\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) cout << j << " ";
        cout << "\n";
    }
}

// 4. Same Number Triangle
//  1
//  2 2
//  3 3 3
void sameNumberTriangle(int n) {
    cout << "\n4. Same-Number Triangle:\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) cout << i << " ";
        cout << "\n";
    }
}

// 5. Increasing Letter Triangle
//  A
//  A B
//  A B C
void letterTriangle(int n) {
    cout << "\n5. Letter Triangle:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j <= i; j++) cout << (char)('A' + j) << " ";
        cout << "\n";
    }
}

// 6. Right-aligned Triangle (spaces on left)
//      *
//     **
//    ***
void rightAlignedTriangle(int n) {
    cout << "\n6. Right-Aligned Triangle:\n";
    for (int i = 1; i <= n; i++) {
        for (int s = 0; s < n-i; s++) cout << " ";
        for (int j = 0; j < i; j++) cout << "*";
        cout << "\n";
    }
}

// ─────────────────────────────────────────────
//  ★★ MEDIUM PATTERNS
// ─────────────────────────────────────────────

// 7. Full Pyramid (Symmetric)
//     *
//    ***
//   *****
void fullPyramid(int n) {
    cout << "\n7. Full Pyramid:\n";
    for (int i = 1; i <= n; i++) {
        for (int s = 0; s < n-i; s++) cout << " ";
        for (int j = 0; j < 2*i-1; j++) cout << "*";
        cout << "\n";
    }
}

// 8. Inverted Full Pyramid
void invertedPyramid(int n) {
    cout << "\n8. Inverted Pyramid:\n";
    for (int i = n; i >= 1; i--) {
        for (int s = 0; s < n-i; s++) cout << " ";
        for (int j = 0; j < 2*i-1; j++) cout << "*";
        cout << "\n";
    }
}

// 9. Diamond = Pyramid + Inverted Pyramid
void diamond(int n) {
    cout << "\n9. Diamond:\n";
    for (int i = 1; i <= n; i++) {
        for (int s = 0; s < n-i; s++) cout << " ";
        for (int j = 0; j < 2*i-1; j++) cout << "*";
        cout << "\n";
    }
    for (int i = n-1; i >= 1; i--) {
        for (int s = 0; s < n-i; s++) cout << " ";
        for (int j = 0; j < 2*i-1; j++) cout << "*";
        cout << "\n";
    }
}

// 10. Hollow Rectangle
//  *****
//  *   *
//  *   *
//  *****
void hollowRectangle(int rows, int cols) {
    cout << "\n10. Hollow Rectangle (" << rows << "x" << cols << "):\n";
    for (int i = 1; i <= rows; i++) {
        for (int j = 1; j <= cols; j++) {
            bool border = (i == 1 || i == rows || j == 1 || j == cols);
            cout << (border ? '*' : ' ');
        }
        cout << "\n";
    }
}

// 11. Hollow Pyramid
void hollowPyramid(int n) {
    cout << "\n11. Hollow Pyramid:\n";
    for (int i = 1; i <= n; i++) {
        for (int s = 0; s < n-i; s++) cout << " ";
        for (int j = 1; j <= 2*i-1; j++) {
            bool border = (j == 1 || j == 2*i-1 || i == n);
            cout << (border ? '*' : ' ');
        }
        cout << "\n";
    }
}

// 12. Floyd's Triangle
//  1
//  2 3
//  4 5 6
//  7 8 9 10
void floydsTriangle(int n) {
    cout << "\n12. Floyd's Triangle:\n";
    int num = 1;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) cout << num++ << " ";
        cout << "\n";
    }
}

// 13. Pascal's Triangle
//       1
//      1 1
//     1 2 1
//    1 3 3 1
void pascalsTriangle(int n) {
    cout << "\n13. Pascal's Triangle:\n";
    for (int i = 0; i < n; i++) {
        // Print leading spaces
        for (int s = 0; s < n-i-1; s++) cout << " ";
        long long c = 1;
        for (int j = 0; j <= i; j++) {
            cout << c << " ";
            c = c * (i - j) / (j + 1);
        }
        cout << "\n";
    }
}

// 14. Number Pyramid (Palindrome-style)
//      1
//    2 1 2
//  3 2 1 2 3
void numberPalindromePyramid(int n) {
    cout << "\n14. Number Palindrome Pyramid:\n";
    for (int i = 1; i <= n; i++) {
        // Spaces
        for (int s = 0; s < n-i; s++) cout << "  ";
        // Decreasing
        for (int j = i; j >= 1; j--) cout << j << " ";
        // Increasing (skip 1 to avoid duplicate center)
        for (int j = 2; j <= i; j++) cout << j << " ";
        cout << "\n";
    }
}

// ─────────────────────────────────────────────
//  ★★★ HARD PATTERNS
// ─────────────────────────────────────────────

// 15. Butterfly Pattern
//  *        *
//  **      **
//  ***    ***
//  ****  ****
//  **********
//  ****  ****
//  ***    ***
//  **      **
//  *        *
void butterfly(int n) {
    cout << "\n15. Butterfly:\n";
    // Upper half
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) cout << "*";
        for (int s = 0; s < 2*(n-i); s++) cout << " ";
        for (int j = 1; j <= i; j++) cout << "*";
        cout << "\n";
    }
    // Lower half
    for (int i = n; i >= 1; i--) {
        for (int j = 1; j <= i; j++) cout << "*";
        for (int s = 0; s < 2*(n-i); s++) cout << " ";
        for (int j = 1; j <= i; j++) cout << "*";
        cout << "\n";
    }
}

// 16. Sandglass (Hourglass)
void sandglass(int n) {
    cout << "\n16. Sandglass:\n";
    // Upper: decreasing stars, increasing spaces
    for (int i = n; i >= 1; i--) {
        for (int s = 0; s < n-i; s++) cout << " ";
        for (int j = 1; j <= 2*i-1; j++) cout << "*";
        cout << "\n";
    }
    // Lower: increasing stars, decreasing spaces
    for (int i = 2; i <= n; i++) {
        for (int s = 0; s < n-i; s++) cout << " ";
        for (int j = 1; j <= 2*i-1; j++) cout << "*";
        cout << "\n";
    }
}

// 17. Spiral Matrix (FAANG Classic — Generate NxN spiral)
/*
  THEORY:
  Use 4 boundary variables: top, bottom, left, right.
  Fill layer by layer:
    → go right across top row  (top++)
    ↓ go down  right column    (right--)
    ← go left  bottom row      (bottom--)
    ↑ go up    left column     (left++)
  Stop when top > bottom || left > right.
*/
vector<vector<int>> generateSpiral(int n) {
    vector<vector<int>> mat(n, vector<int>(n, 0));
    int top = 0, bottom = n-1, left = 0, right = n-1;
    int num = 1;
    while (top <= bottom && left <= right) {
        for (int j = left; j <= right; j++) mat[top][j] = num++;
        top++;
        for (int i = top; i <= bottom; i++) mat[i][right] = num++;
        right--;
        if (top <= bottom) {
            for (int j = right; j >= left; j--) mat[bottom][j] = num++;
            bottom--;
        }
        if (left <= right) {
            for (int i = bottom; i >= top; i--) mat[i][left] = num++;
            left++;
        }
    }
    return mat;
}

void printSpiral(int n) {
    cout << "\n17. Spiral Matrix (" << n << "x" << n << "):\n";
    auto mat = generateSpiral(n);
    for (auto& row : mat) {
        for (int x : row) cout << setw(3) << x;
        cout << "\n";
    }
}

// 18. Zig-Zag Pattern (3 rows)
/*
  Pattern for n=9:
  Row 0:  *   *   *
  Row 1:   * * * *
  Row 2:    *   *
*/
void zigzag(int n) {
    cout << "\n18. Zig-Zag (3 rows):\n";
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < n; col++) {
            bool print = false;
            if (row == 0 && col % 4 == 0)           print = true;
            if (row == 1 && (col % 4 == 1 || col % 4 == 3)) print = true;
            if (row == 2 && col % 4 == 2)           print = true;
            cout << (print ? '*' : ' ');
        }
        cout << "\n";
    }
}

// 19. Wave Print (Matrix) — FAANG Interview
/*
  Print matrix column-by-column in wave:
  Col 0: top→bottom, Col 1: bottom→top, alternating.
*/
void wavePrint(vector<vector<int>>& mat) {
    int rows = mat.size(), cols = mat[0].size();
    cout << "\n19. Wave Print (Matrix):\n";
    cout << "  Matrix:\n";
    for (auto& r : mat) { cout << "  "; for (int x : r) cout << setw(3) << x; cout << "\n"; }
    cout << "  Wave: ";
    for (int j = 0; j < cols; j++) {
        if (j % 2 == 0) {
            for (int i = 0; i < rows; i++) cout << mat[i][j] << " ";
        } else {
            for (int i = rows-1; i >= 0; i--) cout << mat[i][j] << " ";
        }
    }
    cout << "\n";
}

// 20. Boundary Traversal (Clockwise) — FAANG
void boundaryTraversal(vector<vector<int>>& mat) {
    int r = mat.size(), c = mat[0].size();
    cout << "\n20. Boundary Traversal: ";
    // Top row
    for (int j = 0; j < c; j++) cout << mat[0][j] << " ";
    // Right col (skip first)
    for (int i = 1; i < r; i++) cout << mat[i][c-1] << " ";
    // Bottom row (skip last col, reverse)
    if (r > 1) for (int j = c-2; j >= 0; j--) cout << mat[r-1][j] << " ";
    // Left col (skip first, skip last row, bottom up)
    if (c > 1) for (int i = r-2; i > 0; i--) cout << mat[i][0] << " ";
    cout << "\n";
}

// 21. N-Star Patterns (Program-style) — Solid + Hollow Diamond
void solidAndHollowDiamond(int n) {
    cout << "\n21. Hollow Diamond:\n";
    // Upper half
    for (int i = 1; i <= n; i++) {
        for (int s = 0; s < n-i; s++) cout << " ";
        for (int j = 1; j <= 2*i-1; j++) {
            bool border = (j == 1 || j == 2*i-1);
            cout << (border ? '*' : ' ');
        }
        cout << "\n";
    }
    // Lower half
    for (int i = n-1; i >= 1; i--) {
        for (int s = 0; s < n-i; s++) cout << " ";
        for (int j = 1; j <= 2*i-1; j++) {
            bool border = (j == 1 || j == 2*i-1);
            cout << (border ? '*' : ' ');
        }
        cout << "\n";
    }
}

// ─────────────────────────────────────────────
//  ★★★★ FAANG-LEVEL HARD
// ─────────────────────────────────────────────

// 22. Rotate Matrix 90° Clockwise (In-Place)
/*
  THEORY:
  Step 1: Transpose (swap mat[i][j] with mat[j][i])
  Step 2: Reverse each row

  Key insight: transpose + row-reverse = 90° CW rotation
  Can be done IN-PLACE — O(N²) time, O(1) space.
*/
void rotateMatrix90(vector<vector<int>>& mat) {
    int n = mat.size();
    // Step 1: Transpose
    for (int i = 0; i < n; i++)
        for (int j = i+1; j < n; j++)
            swap(mat[i][j], mat[j][i]);
    // Step 2: Reverse each row
    for (auto& row : mat) reverse(row.begin(), row.end());
}

void demoRotateMatrix() {
    cout << "\n22. Rotate Matrix 90° CW (In-Place):\n";
    vector<vector<int>> mat = {{1,2,3},{4,5,6},{7,8,9}};
    cout << "  Before: ";
    for (auto& r : mat) { for (int x : r) cout << x << " "; cout << "| "; }
    rotateMatrix90(mat);
    cout << "\n  After:  ";
    for (auto& r : mat) { for (int x : r) cout << x << " "; cout << "| "; }
    cout << "\n";
}

// 23. Set Matrix Zeroes (FAANG Classic)
/*
  THEORY:
  Naive: use extra O(MN) space. 
  Optimal: use the first row & first col AS markers.
  1. Check if row 0 / col 0 needs zeroing (track with flags).
  2. Use mat[0][j] and mat[i][0] to mark rows/cols to zero.
  3. Process inner matrix, then row 0, then col 0.
  Time: O(MN), Space: O(1)
*/
void setZeroes(vector<vector<int>>& mat) {
    int m = mat.size(), n = mat[0].size();
    bool row0 = false, col0 = false;

    for (int j = 0; j < n; j++) if (mat[0][j] == 0) row0 = true;
    for (int i = 0; i < m; i++) if (mat[i][0] == 0) col0 = true;

    for (int i = 1; i < m; i++)
        for (int j = 1; j < n; j++)
            if (mat[i][j] == 0) { mat[i][0] = 0; mat[0][j] = 0; }

    for (int i = 1; i < m; i++)
        for (int j = 1; j < n; j++)
            if (mat[i][0] == 0 || mat[0][j] == 0) mat[i][j] = 0;

    if (row0) for (int j = 0; j < n; j++) mat[0][j] = 0;
    if (col0) for (int i = 0; i < m; i++) mat[i][0] = 0;
}

// 24. Pascal's Triangle — Return All Rows (FAANG)
vector<vector<long long>> pascalAllRows(int n) {
    vector<vector<long long>> tri;
    for (int i = 0; i < n; i++) {
        vector<long long> row(i+1, 1);
        for (int j = 1; j < i; j++) row[j] = tri[i-1][j-1] + tri[i-1][j];
        tri.push_back(row);
    }
    return tri;
}

// 25. Print Diagonal of Matrix (Both diagonals)
void printDiagonals(vector<vector<int>>& mat) {
    int n = mat.size();
    cout << "\n25. Diagonals:\n  Primary:   ";
    for (int i = 0; i < n; i++) cout << mat[i][i] << " ";
    cout << "\n  Secondary: ";
    for (int i = 0; i < n; i++) cout << mat[i][n-1-i] << " ";
    cout << "\n";
}

// ─────────────────────────────────────────────
//  INTERVIEW QUESTIONS
// ─────────────────────────────────────────────
/*
  Q1: How do you code a pattern with both ascending and descending structure?
      → Split into two loops: first for upper half (i: 1→N),
        second for lower half (i: N-1→1). Each half has its own formula.

  Q2: What is the time/space complexity of spiral generation?
      → O(N²) time, O(N²) space (for the output matrix).
        CANNOT be done better — must fill all N² cells.

  Q3: What is the number of stars in row i of a full pyramid (1-indexed)?
      → 2*i - 1.   (Spaces before = N - i)

  Q4: How do you rotate a matrix 90° CW in-place?
      → Transpose (swap [i][j] and [j][i]) then reverse each row.
        This avoids allocating a new matrix — O(1) extra space.

  Q5: How to set matrix zeroes without O(MN) space?
      → Use first row and first column as marker arrays.
        Handle their own zeroing with separate boolean flags.
        O(1) extra space, O(MN) time.

  Q6: Pascal's Triangle: give the value at row r, col c in O(r) time.
      → C(r, c) = r! / (c! * (r-c)!)
        Compute iteratively: start with 1, multiply/divide in loop.
        Never compute factorial directly — overflow risk.
*/

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "=====================================================\n";
    cout << "  TOPIC 31: PATTERN PRINTING — BASICS TO FAANG     \n";
    cout << "  Right Triangle, Pyramid, Diamond, Spiral,         \n";
    cout << "  Butterfly, Zig-Zag, Matrix Rotation, Pascal's     \n";
    cout << "=====================================================\n\n";

    int N = 5;

    // ── Basic ──────────────────────
    rightTriangle(N);
    invertedRightTriangle(N);
    numberTriangle(N);
    sameNumberTriangle(N);
    letterTriangle(N);
    rightAlignedTriangle(N);

    // ── Medium ─────────────────────
    fullPyramid(N);
    invertedPyramid(N);
    diamond(N);
    hollowRectangle(4, 8);
    hollowPyramid(N);
    floydsTriangle(N);
    pascalsTriangle(N);
    numberPalindromePyramid(N);

    // ── Hard ───────────────────────
    butterfly(N);
    sandglass(N);
    printSpiral(N);
    zigzag(9);

    vector<vector<int>> mat = {{1,2,3,4},{5,6,7,8},{9,10,11,12}};
    wavePrint(mat);
    boundaryTraversal(mat);
    solidAndHollowDiamond(N);

    // ── FAANG ──────────────────────
    demoRotateMatrix();

    vector<vector<int>> z = {{1,1,1},{1,0,1},{1,1,1}};
    setZeroes(z);
    cout << "\n23. Set Matrix Zeroes:\n  ";
    for (auto& r : z) { for (int x : r) cout << x << " "; } cout << "\n";

    cout << "\n24. Pascal's Triangle (all rows):\n";
    for (auto& row : pascalAllRows(6)) {
        cout << "  ";
        for (long long x : row) cout << x << " ";
        cout << "\n";
    }

    vector<vector<int>> sq = {{1,2,3},{4,5,6},{7,8,9}};
    printDiagonals(sq);

    cout << "\n  [All 25 patterns demonstrated: basic → FAANG level]\n";
    return 0;
}
