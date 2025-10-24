#include <vector>
#include <iostream>
using namespace std;

class Solution {
public:
    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = isConnected.size();
        vector<bool> visited(n, false);
        int provinces = 0;
        
        // Visit each city
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                // Start DFS from this city to find all connected cities
                dfs(isConnected, visited, i);
                provinces++; // Each DFS finds one province
            }
        }
        
        return provinces;
    }
    
private:
    void dfs(vector<vector<int>>& isConnected, vector<bool>& visited, int city) {
        visited[city] = true;
        
        // Check all other cities
        for (int j = 0; j < isConnected.size(); j++) {
            // If city j is connected to current city and not visited yet
            if (isConnected[city][j] == 1 && !visited[j]) {
                dfs(isConnected, visited, j);
            }
        }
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
