# Graph Theory: Number of Provinces Problem

## Problem Statement
Given an n×n adjacency matrix `isConnected` where `isConnected[i][j] = 1` if cities i and j are directly connected, find the number of provinces (connected components).

## Graph Theory Concepts

### What is a Graph?
- **Vertices (Nodes)**: Cities in our problem
- **Edges**: Direct connections between cities
- **Adjacency Matrix**: A 2D array where `matrix[i][j]` indicates if there's an edge between vertices i and j

### Connected Components
A connected component is a subgraph where:
- Every pair of vertices is connected by a path
- No vertex in the component is connected to any vertex outside the component

In this problem, a "province" is exactly a connected component!

## Example Analysis

```
isConnected = [[1,1,0],[1,1,0],[0,0,1]]
```

This represents:
- City 0 ↔ City 1 (connected)
- City 2 (isolated)

**Provinces:**
- Province 1: Cities {0, 1}
- Province 2: City {2}
- **Answer: 2 provinces**

## Solution Approaches

### 1. Depth-First Search (DFS)

**Algorithm:**
1. Keep track of visited cities
2. For each unvisited city, start DFS to explore all connected cities
3. Each DFS traversal finds one complete province
4. Count the number of DFS traversals

**Key Points:**
- Use recursion to explore all connected cities
- Mark cities as visited to avoid revisiting
- Each DFS call explores one entire connected component

### 2. Union-Find (Disjoint Set Union)

**Algorithm:**
1. Initially, each city is its own component
2. For each connection, merge the components of the two cities
3. Count the number of distinct root components

**Key Optimizations:**
- **Path Compression**: Make every node point directly to the root
- **Union by Rank**: Always attach smaller tree under root of larger tree

## Time and Space Complexity

### DFS Solution:
- **Time Complexity**: O(n²) - We visit each city once, and for each city, we check all other cities
- **Space Complexity**: O(n) - For the visited array and recursion stack

### Union-Find Solution:
- **Time Complexity**: O(n² × α(n)) where α(n) is the inverse Ackermann function (practically constant)
- **Space Complexity**: O(n) - For parent and rank arrays

## When to Use Each Approach

**Use DFS when:**
- You need to explore the structure of connected components
- The graph is sparse (fewer edges)
- You want simpler implementation

**Use Union-Find when:**
- You only need to count components
- The graph is dense (many edges)
- You need to handle dynamic connectivity queries

## Test Cases

1. **Example 1**: `[[1,1,0],[1,1,0],[0,0,1]]` → 2 provinces
2. **All isolated**: `[[1,0,0],[0,1,0],[0,0,1]]` → 3 provinces  
3. **All connected**: `[[1,1,1],[1,1,1],[1,1,1]]` → 1 province

Both solutions handle all test cases correctly!
