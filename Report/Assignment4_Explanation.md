# Assignment 4 — Beginner-Friendly Learning & Viva Guide

**Student:** Fahad Hussain (`F24-0638`, Section C)  
**Project:** Haripur City Information & Navigation System (`RR = 38`, `T = 3`, `U = 8`)  
**Source File:** `Source_Code/Assignment4.cpp`

---

## 1. Personalized Parameters at a Glance

- `RR = 38`, `T = 3`, `U = 8`
- Hash Table Size: `m = 11 + (38 mod 5) = 14`
- Hash Function: `h(key) = (ASCII Sum(key) + 38) mod 14` (spaces included)
- BST Keys (`key_i = (38 + 13 × i) mod 100`): `38, 51, 64, 77, 90, 03, 16, 29, 42, 55`
- Graph Start Vertex: `38 mod 7 = 3` (`DHQ Hospital Haripur`)
- Graph Destination Vertex: `(38 + 3) mod 7 = 6` (`Harkishan Garh Fort`)

---

## 2. Data Structures & Algorithms Explained

### A. Hash Table (Separate Chaining & Linear Probing)
- **Definition:** A structure that maps a text key (like `"Home of Fahad Hussain"`) to an array index using a mathematical **hash function**, enabling very fast average-time lookups.
- **Collision:** Happens when two different keys produce the same hash index:
  - Index `0`: `DHQ Hospital Haripur` and `Harkishan Garh Fort`
  - Index `2`: `Haripur District Library` and `Haripur City Park`
- **Separate Chaining:** Each array slot points to a singly linked list. Colliding keys simply attach to that list.
- **Linear Probing:** All keys sit directly inside the array. If slot `h` is occupied, we try `(h + 1) mod m`, `(h + 2) mod m`, etc. until a free slot is found.
  - `Harkishan Garh Fort` hashes to `0` (occupied) → stored at `1`.
  - `Haripur City Park` hashes to `2` (occupied) → stored at `3`.
- **Load Factor:** `α = Stored keys / Table size = 10 / 14 ≈ 0.7143` (after deleting 1 key in chaining: `9 / 14 ≈ 0.6429`).
- **Time Complexity:** Average **O(1)** for insert/search/delete; worst **O(n)** if every key collides.

### B. Binary Search Tree (BST)
- **Definition:** A binary tree where every node satisfies: all keys in the **left subtree < node's key < all keys in the right subtree**.
- **Traversals for my tree (before root deletion):**
  - **Inorder (Left, Root, Right):** `3, 16, 29, 38, 42, 51, 55, 64, 77, 90` (always sorted!)
  - **Preorder (Root, Left, Right):** `38, 3, 16, 29, 51, 42, 64, 55, 77, 90`
  - **Postorder (Left, Right, Root):** `29, 16, 3, 42, 55, 90, 77, 64, 51, 38`
- **Height (in edges):** Empty = `-1`, single node = `0`. Longest path `38 -> 51 -> 64 -> 77 -> 90` has **4 edges**, so height = **`4`**.
- **Root Deletion (key `38`):** `38` has **two children**, so we replace it with its **inorder successor** — the smallest key in its right subtree, which is **`42`**. Updated inorder: `3, 16, 29, 42, 51, 55, 64, 77, 90`.
- **Time Complexity:** Average **O(log n)**, worst **O(n)** (skewed tree).

### C. Graph, Adjacency List, BFS & DFS
- **Graph:** Vertices (`0–6`) represent 7 real Haripur locations; undirected weighted edges represent 12 direct roads.
- **Adjacency List:** An array of 7 linked-list heads (`AdjNode* head[7]`), where each node stores `(neighbor, distanceKm)`. Uses only **O(V + E)** memory.
- **Alphabetical Neighbor Ordering:** Both BFS and DFS collect a vertex's neighbors and sort them using our manual bubble sort by `GRAPH_LOCATIONS[v]` so neighbors are always visited in **alphabetical order**.
- **BFS (Breadth-First Search):** Uses our manual **array-based circular queue** (`IntArrayQueue`) to explore level by level from vertex `3`. Also confirms the graph is **connected** (7/7 reached).
- **DFS (Depth-First Search):** Uses recursion to dive as deep as possible along one branch before backtracking.
- **Time Complexity:** **O(V + E)** (plus small sorting cost per neighbor list for alphabetical ordering).

### D. Binary Min-Heap & Dijkstra's Algorithm
- **Binary Min-Heap:** A complete binary tree stored in an array (`parent = (i-1)/2`, `left = 2*i+1`, `right = 2*i+2`) where the smallest `(distance, vertex)` pair is always at index `0`.
  - Equal-distance tie-breaker: smaller vertex number comes first.
- **Dijkstra's Algorithm:** Finds shortest paths from Start vertex `3` to all other vertices (and Destination `6`):
  - Uses **lazy insertion**: whenever a shorter path to `v` is found, we push a new `(newDist, v)` entry into the min-heap.
  - When an outdated entry `(d, u)` is popped where `d > dist[u]`, we simply ignore it.
  - Tracks `prev[v]` to reconstruct the exact route from `3` to `6`.
- **Time Complexity:** With adjacency list + binary min-heap: **O((V + E) log V)**.

### E. Topological Sorting (Kahn's Algorithm) & Cycle Detection
- **DAG (Directed Acyclic Graph):** Models course prerequisites where `A -> B` means course `A` must be taken before course `B`.
- **Kahn's Algorithm:** Counts indegrees of all 6 courses, puts every 0-indegree course in a manual `IntArrayQueue`, repeatedly pops a course, records it, and reduces its neighbors' indegrees.
- **Cycle Detection:** Adding the reverse edge `Data Structures -> Object-Oriented Programming` traps both courses with non-zero indegrees. Only **1 out of 6** courses (`Programming Fundamentals`) is processed. Since `processed < 6`, a **cycle is detected**!
- **Time Complexity:** **O(V + E)**.

---

## 3. Hand-Drawn BST Diagram Instructions (Part 2)

On a **separate blank page** of your printed report, draw with a **pen** the BST **BEFORE deleting root `38`**, using the exact structure below:

```text
                38  (ROOT)
              /    \
             3      51
              \    /  \
              16  42   64
                \     /  \
                29   55   77
                            \
                             90
```
Make sure every node circle, key value (`38, 51, 64, 77, 90, 3, 16, 29, 42, 55`), left/right angle, and `(ROOT)` label are clearly drawn by hand!

---

## 4. 16 Viva Questions & Simple Answers (Assignment 4)

1. **What is a hash function and how is yours computed?**  
   A function that converts a key into an array index. Mine sums the ASCII codes of all characters (including spaces), adds `RR = 38`, and takes `mod 14`.
2. **Why did you include spaces in the ASCII sum?**  
   Because space (`' '`) is a valid ASCII character (code `32`), and the assignment explicitly requires including spaces.
3. **What is a hash collision?**  
   When two distinct keys map to the exact same table index (e.g., `DHQ Hospital Haripur` and `Harkishan Garh Fort` both map to index `0`).
4. **Compare Separate Chaining and Linear Probing.**  
   Chaining stores colliding keys in a linked list at the same index (extra pointer memory, never fills prematurely). Linear probing stores everything in the array by checking the next free slot (no pointers, better cache locality, but risks primary clustering).
5. **What is the load factor formula and your value?**  
   `Stored keys / Table size = 10 / 14 ≈ 0.7143` (and `9 / 14 ≈ 0.6429` after deleting one key).
6. **What is the key rule of a Binary Search Tree?**  
   Every key in a node's left subtree is smaller than the node's key, and every key in its right subtree is greater.
7. **Which BST traversal always prints keys in sorted ascending order?**  
   **Inorder traversal** (Left → Root → Right).
8. **How is tree height defined in this assignment?**  
   The number of **edges** on the longest root-to-leaf path (empty tree = `-1`, single node = `0`). My tree's height is `4`.
9. **What is an inorder successor and why is it used in deletion?**  
   The smallest key in a node's right subtree. Replacing a two-child deleted node (`38`) with its inorder successor (`42`) preserves the BST ordering property.
10. **Why is an adjacency list preferred over an adjacency matrix for road networks?**  
    Road networks are sparse (each location connects to only a few nearby roads), so adjacency lists save memory (**O(V + E)** vs **O(V²)**).
11. **How did you ensure BFS and DFS visit neighbors alphabetically?**  
    Before looping through a vertex's neighbors, `getSortedNeighbors()` copies them into a small array and sorts them by their location name string using bubble sort.
12. **What is the difference between BFS and DFS?**  
    BFS uses a **queue** to visit closer vertices first (level by level); DFS uses **recursion/stack** to go deep down one path before backtracking.
13. **Why did you use lazy insertion in Dijkstra's algorithm?**  
    Instead of building a complicated `decreaseKey()` operation in the min-heap, whenever a shorter distance is discovered we insert a new pair and simply ignore older, larger duplicates when popped.
14. **How does your min-heap break ties when two distances are equal?**  
    `isLess(a, b)` checks `a.vertex < b.vertex` when `a.distance == b.distance`, so the smaller vertex number comes first.
15. **What is the time complexity of Dijkstra with an adjacency list and binary min-heap?**  
    **O((V + E) log V)**, much faster than **O(V²)** on large sparse graphs.
16. **How does Kahn's Algorithm detect a cycle in a directed graph?**  
    If a cycle exists, vertices inside the cycle never reach indegree `0` and are never pushed to the queue. Thus `processed < totalVertices` proves a cycle exists.
