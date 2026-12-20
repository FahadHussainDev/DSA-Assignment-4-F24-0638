# Assignment 4 — Haripur City Information & Navigation System

- **Student Name:** Fahad Hussain
- **Roll Number:** F24-0638
- **Section:** C
- **University:** University of Haripur
- **Department:** Information Technology
- **Course:** Data Structures and Algorithms
- **Language:** C++17 (custom implementations only — no STL containers or built-in DSA algorithms)

## Project Description

A menu-driven C++ application simulating a **Haripur City Information and Navigation System** using personalized parameters derived from roll number `F24-0638` (`RR = 38`, `T = 3`, `U = 8`, Hash Table Size `m = 14`, Start Vertex `3`, Destination Vertex `6`). It prints a mandatory identification banner with the live system date and time on startup and implements hashing, BST, graphs, traversals, Dijkstra's shortest-path algorithm with a custom binary min-heap, and Kahn's topological sorting with cycle detection.

## Implemented Features & Data Structures

1. **Hash Table (Table Size `m = 14`):**
   - Hash function `h(key) = (ASCII Sum(key) + 38) mod 14` (spaces included) for 10 unique Haripur locations including `Home of Fahad Hussain`.
   - **Separate Chaining** (array of custom linked-list heads): `insert()`, `search()`, `deleteKey()`, `display()`, collision identification, load factor.
   - **Linear Probing** (array with state flags): probe sequence trace, collision count, empty slot display, comparison with chaining.
2. **Binary Search Tree (Pointer-Based):** Exact key sequence `38, 51, 64, 77, 90, 03, 16, 29, 42, 55`; `insert()`, `search()`, `deleteNode()` (inorder successor), `inorder()`, `preorder()`, `postorder()`, `findMinimum()`, `findMaximum()`, `calculateHeight()` (edges: single node = 0, empty = -1), `displayTree()`.
3. **Graph, BFS & DFS (Adjacency List):** 7 real Haripur locations (vertices 0–6), 12 undirected weighted road connections, manual array-based queue for BFS, recursive DFS, both visiting neighbors in **alphabetical order of location names** starting from vertex `3`.
4. **Dijkstra's Algorithm & Binary Min-Heap:** Custom array-based binary min-heap (`insert()`, `extractMin()`, `display()`, `heapifyUp()`, `heapifyDown()`) with distance + smaller-vertex tie-breaking, lazy insertion, outdated-entry skipping, shortest distances to all 7 vertices, reconstructed shortest path `3 -> 6`, and internal heap array printout for the first 5 successful heap operations.
5. **Topological Sorting & Cycle Detection:** 6 academic courses with 8 logical prerequisite edges, manual array-based queue implementing Kahn's Algorithm, followed by adding reverse edge `Data Structures -> Object-Oriented Programming` to detect a cycle.

> **Important Note on Road Distances:** The `defaultRoads[]` distances in `Assignment4.cpp` are **unverified placeholders** included only so the code compiles and runs cleanly during testing. Replace them with your verified **Google Maps** driving distances (or enter them via Menu Option 7) before taking final submission screenshots.

## Compilation Instructions

From inside the `Assignment4/` folder:

```bash
g++ -std=c++17 Source_Code/Assignment4.cpp -o Assignment4
```

*(Optional warning check: `g++ -std=c++17 -Wall -Wextra Source_Code/Assignment4.cpp -o Assignment4`)*

## Running Instructions

- **Windows (PowerShell / CMD):**
  ```powershell
  .\Assignment4.exe
  ```
- **Ubuntu / Linux / macOS:**
  ```bash
  ./Assignment4
  ```

Select **Option 6** in the main menu to run the complete practical demonstration across Parts 1–5, or use Option 7 to enter your verified Google Maps road distances at runtime.

## Folder Structure

```text
Assignment4/
├── README.md
├── Source_Code/
│   └── Assignment4.cpp
├── Screenshots/
│   ├── Hashing/
│   ├── BST/
│   ├── Graph_BFS_DFS/
│   ├── Dijkstra/
│   ├── Topological_Sorting/
│   └── Google_Maps/
└── Report/
    ├── Assignment4_Report.pdf
    └── Assignment4_Explanation.md
```
