#include <vector>
#include <iostream>
using namespace std;

class UnionFind {
private:
    vector<int> parent;
    vector<int> rank;
    
public:
    UnionFind(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        // Initially, each city is its own parent
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }
    
    // Find the root of city x
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); // Path compression
        }
        return parent[x];
    }
    
    // Union cities x and y
    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        
        if (rootX != rootY) {
            // Union by rank
            if (rank[rootX] < rank[rootY]) {
                parent[rootX] = rootY;
            } else if (rank[rootX] > rank[rootY]) {
                parent[rootY] = rootX;
            } else {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
        }
    }
    
    // Count number of distinct components
    int countComponents() {
        int count = 0;
        for (int i = 0; i < parent.size(); i++) {
            if (parent[i] == i) { // Root of its component
                count++;
            }
        }
        return count;
    }
};

class Solution {
public:
    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = isConnected.size();
        UnionFind uf(n);
        
        // Process all connections
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) { // Only check upper triangle
                if (isConnected[i][j] == 1) {
                    uf.unite(i, j);
                }
            }
        }
        
        return uf.countComponents();
    }
};

// Test function
int main() {
    Solution sol;
    
    // Test case 1: [[1,1,0],[1,1,0],[0,0,1]]
    vector<vector<int>> test1 = {{1,1,0},{1,1,0},{0,0,1}};
    cout << "Test 1: " << sol.findCircleNum(test1) << " provinces" << endl;
    
    // Test case 2: [[1,0,0],[0,1,0],[0,0,1]] - all cities isolated
    vector<vector<int>> test2 = {{1,0,0},{0,1,0},{0,0,1}};
    cout << "Test 2: " << sol.findCircleNum(test2) << " provinces" << endl;
    
    // Test case 3: [[1,1,1],[1,1,1],[1,1,1]] - all cities connected
    vector<vector<int>> test3 = {{1,1,1},{1,1,1},{1,1,1}};
    cout << "Test 3: " << sol.findCircleNum(test3) << " provinces" << endl;
    
    return 0;
}
