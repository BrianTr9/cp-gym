/*
SOLPIN - Matrix Rotation and Range Sum Query
Problem:
- Given matrix m × n
- Type 0 query: Shift matrix (D rows down, R columns right) - circular
- Type 1 query: Sum of rectangle (x1,y1) to (x2,y2) after shifts

Example:
Input:
3 4
1 2 3 4
5 6 7 8
9 1 2 3
3
0 1 2
1 1 1 2 3
0 0 1

Output:
28
28

Solution 1: Segment Tree 2D - O(mn log²(mn) + q log²(mn))
Solution 2: Prefix Sum 2D with Tiling - O(mn + q) [OPTIMAL]
*/

// #define ALL(v) (v).begin(), (v).end()
// #define pb push_back

// #define fi first
// #define se second
// #define mp make_pair
// #define ii pair<int, int>

// #define FOR(i, a, b) for (int i = (a), _b = (b); i <= _b; i++)
// #define FORD(i, b, a) for (int i = (b), _a = (a); i >= _a; i--)
// #define REP(i, n) for (int i = 0, _n = (n); i < _n; i++)

// #define MASK(i) (1LL << (i))
// #define BIT(x, i) (((x) >> (i)) & 1LL)

// #define ll long long
// #define ld long double

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 505;
const int MAXQ = 5e4 + 5;

int m, n;              // m rows, n columns
long long a[MAXN][MAXN];      // Original matrix
int q;                 // Number of queries

int offsetRow = 0;     // Current row offset
int offsetCol = 0;     // Current column offset

// =============================================================================
// SOLUTION 1: SEGMENT TREE 2D 
// =============================================================================
namespace SegmentTree2D {
    long long tree[MAXN * 4][MAXN * 4];
    long long matrix[MAXN][MAXN];
    int rows, cols;
    
    // Build inner tree (columns)
    void buildY(int vx, int lx, int rx, int vy, int ly, int ry) {
        if (ly == ry) {
            if (lx == rx) {
                tree[vx][vy] = matrix[lx][ly];
            } else {
                tree[vx][vy] = tree[vx * 2][vy] + tree[vx * 2 + 1][vy];
            }
        } else {
            int my = (ly + ry) / 2;
            buildY(vx, lx, rx, vy * 2, ly, my);
            buildY(vx, lx, rx, vy * 2 + 1, my + 1, ry);
            tree[vx][vy] = tree[vx][vy * 2] + tree[vx][vy * 2 + 1];
        }
    }
    
    // Build outer tree (rows)
    void buildX(int vx, int lx, int rx) {
        if (lx != rx) {
            int mx = (lx + rx) / 2;
            buildX(vx * 2, lx, mx);
            buildX(vx * 2 + 1, mx + 1, rx);
        }
        buildY(vx, lx, rx, 1, 1, cols);
    }
    
    // Query columns
    long long queryY(int vx, int vy, int ly, int ry, int y1, int y2) {
        if (y1 > y2) return 0;
        if (ly == y1 && ry == y2) return tree[vx][vy];
        int my = (ly + ry) / 2;
        if (y2 <= my) return queryY(vx, vy * 2, ly, my, y1, y2);
        if (y1 > my) return queryY(vx, vy * 2 + 1, my + 1, ry, y1, y2);
        return queryY(vx, vy * 2, ly, my, y1, my) + 
               queryY(vx, vy * 2 + 1, my + 1, ry, my + 1, y2);
    }
    
    // Query rows
    long long queryX(int vx, int lx, int rx, int x1, int x2, int y1, int y2) {
        if (x1 > x2) return 0;
        if (lx == x1 && rx == x2) return queryY(vx, 1, 1, cols, y1, y2);
        int mx = (lx + rx) / 2;
        if (x2 <= mx) return queryX(vx * 2, lx, mx, x1, x2, y1, y2);
        if (x1 > mx) return queryX(vx * 2 + 1, mx + 1, rx, x1, x2, y1, y2);
        return queryX(vx * 2, lx, mx, x1, mx, y1, y2) + 
               queryX(vx * 2 + 1, mx + 1, rx, mx + 1, x2, y1, y2);
    }
    
    // Transform coordinates with offset
    void transformCoord(int &x, int &y) {
        x = ((x - 1 + offsetRow) % rows) + 1;
        y = ((y - 1 + offsetCol) % cols) + 1;
    }
    
    // Query rectangle with coordinate transformation
    long long queryRectangle(int x1, int y1, int x2, int y2) {
        // Transform all 4 corners
        int tx1 = ((x1 - 1 + offsetRow) % rows) + 1;
        int ty1 = ((y1 - 1 + offsetCol) % cols) + 1;
        int tx2 = ((x2 - 1 + offsetRow) % rows) + 1;
        int ty2 = ((y2 - 1 + offsetCol) % cols) + 1;
        
        long long result = 0;
        
        // Handle wrap-around for rows
        if (tx1 <= tx2) {
            // No wrap in rows
            if (ty1 <= ty2) {
                // No wrap in columns
                result = queryX(1, 1, rows, tx1, tx2, ty1, ty2);
            } else {
                // Wrap in columns: [ty1..cols] + [1..ty2]
                result = queryX(1, 1, rows, tx1, tx2, ty1, cols) +
                        queryX(1, 1, rows, tx1, tx2, 1, ty2);
            }
        } else {
            // Wrap in rows: [tx1..rows] + [1..tx2]
            if (ty1 <= ty2) {
                // No wrap in columns
                result = queryX(1, 1, rows, tx1, rows, ty1, ty2) +
                        queryX(1, 1, rows, 1, tx2, ty1, ty2);
            } else {
                // Wrap in both rows and columns
                result = queryX(1, 1, rows, tx1, rows, ty1, cols) +
                        queryX(1, 1, rows, tx1, rows, 1, ty2) +
                        queryX(1, 1, rows, 1, tx2, ty1, cols) +
                        queryX(1, 1, rows, 1, tx2, 1, ty2);
            }
        }
        
        return result;
    }
    
    void init(int _m, int _n) {
        rows = _m;
        cols = _n;
        // Copy original matrix
        for (int i = 1; i <= rows; i++) {
            for (int j = 1; j <= cols; j++) {
                matrix[i][j] = a[i][j];
            }
        }
        buildX(1, 1, rows);
    }
    
    void solve() {
        init(m, n);
        
        for (int i = 1; i <= q; i++) {
            int type;
            cin >> type;
            
            if (type == 0) {
                // Rotate: D rows down, R columns right
                int D, R;
                cin >> D >> R;
                offsetRow = (offsetRow + D) % m;
                offsetCol = (offsetCol + R) % n;
            } else {
                // Query sum
                int x1, y1, x2, y2;
                cin >> x1 >> y1 >> x2 >> y2;
                cout << queryRectangle(x1, y1, x2, y2) << '\n';
            }
        }
    }
}

// =============================================================================
// SOLUTION 2: PREFIX SUM 2D with TILING (Optimal)
// =============================================================================
namespace PrefixSum2D {
    long long mat[MAXN * 2][MAXN * 2];    // Tiled matrix (2x size)
    long long prefix[MAXN * 2][MAXN * 2]; // Prefix sum array
    int rows, cols;
    int X = 1, Y = 1;              // Current offset (1-indexed)
    
    // Build 2D prefix sum array
    void buildPrefixSum() {
        for (int i = 1; i <= 2 * rows; i++) {
            for (int j = 1; j <= 2 * cols; j++) {
                prefix[i][j] = mat[i][j] 
                             + prefix[i - 1][j] 
                             + prefix[i][j - 1] 
                             - prefix[i - 1][j - 1];
            }
        }
    }
    
    // Query rectangle sum in O(1)
    long long getSum(int x1, int y1, int x2, int y2) {
        return prefix[x2][y2] 
             - prefix[x2][y1 - 1] 
             - prefix[x1 - 1][y2] 
             + prefix[x1 - 1][y1 - 1];
    }
    
    void init(int _m, int _n) {
        rows = _m;
        cols = _n;
        
        // Create tiled matrix (replicate 4 times)
        for (int i = 1; i <= 2 * rows; i++) {
            for (int j = 1; j <= 2 * cols; j++) {
                // Map to original matrix
                int origI = (i > rows) ? (i - rows) : i;
                int origJ = (j > cols) ? (j - cols) : j;
                mat[i][j] = a[origI][origJ];
            }
        }
        
        buildPrefixSum();
    }
    
    void solve() {
        init(m, n);
        
        for (int i = 1; i <= q; i++) {
            int type;
            cin >> type;
            
            if (type == 0) {
                // Rotate: D rows down, R columns right
                int D, R;
                cin >> D >> R;
                
                // Update offset (circular)
                X += D;
                Y += R;
                
                // Normalize to [1..rows] and [1..cols]
                if (X > rows) X -= rows;
                if (Y > cols) Y -= cols;
                
            } else {
                // Query sum with offset
                int x1, y1, x2, y2;
                cin >> x1 >> y1 >> x2 >> y2;
                
                // Transform coordinates
                int realX1 = X + x1 - 1;
                int realY1 = Y + y1 - 1;
                int realX2 = X + x2 - 1;
                int realY2 = Y + y2 - 1;
                
                cout << getSum(realX1, realY1, realX2, realY2) << '\n';
            }
        }
    }
}

void input() {
    cin >> m >> n;
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }
    cin >> q;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    
    freopen("SOLPIN.INP", "r", stdin);
    freopen("SOLPIN.OUT", "w", stdout);
    
    input();
    PrefixSum2D::solve();  
    // SegmentTree2D::solve(); // Use for educational version
    
    return 0;
}

