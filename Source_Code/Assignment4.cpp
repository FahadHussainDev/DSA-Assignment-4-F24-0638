// ============================================================================
// UNIVERSITY OF HARIPUR | DEPARTMENT OF INFORMATION TECHNOLOGY
// DATA STRUCTURES AND ALGORITHMS - ASSIGNMENT 4
// Project         : Haripur City Information & Navigation System
// Student Name    : Fahad Hussain
// Roll Number     : F24-0638
// Section         : C
// Language        : C++ (No STL containers or built-in DSA algorithms)
// ============================================================================

#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <limits>

using namespace std;

// --------------------- STUDENT & PERSONALIZED CONSTANTS ---------------------
const string STUDENT_NAME = "Fahad Hussain";
const string ROLL_NUMBER  = "F24-0638";
const string SECTION      = "C";

const int RR = 38;                  // Last two digits of F24-0638
const int T  = RR / 10;             // Tens digit = 3
const int U  = RR % 10;             // Units digit = 8

// Part 1: Hash Table
const int HASH_SIZE = 11 + (RR % 5); // m = 11 + 3 = 14
const int NUM_HASH_KEYS = 10;

// Part 2: Binary Search Tree
const int NUM_BST_KEYS = 10;

// Part 3 & 4: Graph & Dijkstra
const int NUM_VERTICES = 7;
const int START_VERTEX = RR % 7;        // 38 mod 7 = 3
const int DEST_VERTEX  = (RR + 3) % 7;  // 41 mod 7 = 6
const int MAX_EDGES    = 12;
const double INF_DIST  = 1e9;

// Part 5: Topological Sorting
const int NUM_COURSES  = 6;

// -------------------------- INPUT HELPER FUNCTIONS --------------------------
void clearBadInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readIntInRange(const string& prompt, int minVal, int maxVal) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal && val <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cout << "Invalid input. Please enter a number between "
             << minVal << " and " << maxVal << ".\n";
        clearBadInput();
    }
}

double readPositiveDouble(const string& prompt) {
    double val;
    while (true) {
        cout << prompt;
        if (cin >> val && val > 0.0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cout << "Invalid input. Please enter a positive distance in km.\n";
        clearBadInput();
    }
}

string readNonEmptyLine(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        getline(cin, line);
        if (!line.empty()) return line;
        cout << "Input cannot be empty. Please try again.\n";
    }
}

string formatTwoDigits(int x) {
    if (x >= 0 && x < 10) return "0" + to_string(x);
    return to_string(x);
}

// ------------------------ MANDATORY PROGRAM BANNER --------------------------
void displayBanner() {
    time_t now = time(nullptr);
    tm* localTime = localtime(&now);

    cout << "\n========================================================\n";
    cout << "             DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                    ASSIGNMENT 4\n\n";
    cout << "Student Name : " << STUDENT_NAME << "\n";
    cout << "Roll Number  : " << ROLL_NUMBER << "\n";
    cout << "Section      : " << SECTION << "\n";
    cout << "Date         : " << put_time(localTime, "%Y-%m-%d") << "\n";
    cout << "Time         : " << put_time(localTime, "%H:%M:%S") << "\n\n";
    cout << "========================================================\n";
}

// ============================================================================
// PART 1: HASH TABLE (SEPARATE CHAINING & LINEAR PROBING)
// ============================================================================
const string HARIPUR_KEYS[NUM_HASH_KEYS] = {
    "Home of Fahad Hussain",
    "University of Haripur",
    "DHQ Hospital Haripur",
    "Haripur Railway Station",
    "Haripur Central Bazaar",
    "Haripur District Library",
    "Harkishan Garh Fort",
    "Haripur Central Jamia Mosque",
    "General Bus Stand Haripur",
    "Haripur City Park"
};

// Sum ASCII values of EVERY character in key (including spaces)
int asciiSum(const string& key) {
    int sum = 0;
    for (int i = 0; i < (int)key.length(); i++) {
        sum += static_cast<unsigned char>(key[i]);
    }
    return sum;
}

// Hash function: h(key) = (ASCII Sum(key) + RR) mod m
int hashFunction(const string& key) {
    return (asciiSum(key) + RR) % HASH_SIZE;
}

// ---------------------- A. Separate Chaining Hash Table ---------------------
class ChainingHashTable {
private:
    struct Node {
        string key;
        Node* next;
        Node(const string& k) : key(k), next(nullptr) {}
    };

    Node* buckets[HASH_SIZE];
    int storedCount;

public:
    ChainingHashTable() : storedCount(0) {
        for (int i = 0; i < HASH_SIZE; i++) {
            buckets[i] = nullptr;
        }
    }

    ~ChainingHashTable() {
        for (int i = 0; i < HASH_SIZE; i++) {
            Node* curr = buckets[i];
            while (curr != nullptr) {
                Node* temp = curr;
                curr = curr->next;
                delete temp;
            }
            buckets[i] = nullptr;
        }
        storedCount = 0;
    }

    // Returns true if a collision occurred (bucket already non-empty)
    bool insert(const string& key, int& indexOut) {
        indexOut = hashFunction(key);
        bool collided = (buckets[indexOut] != nullptr);

        // Append at end of chain to preserve insertion order
        Node* newNode = new Node(key);
        if (buckets[indexOut] == nullptr) {
            buckets[indexOut] = newNode;
        } else {
            Node* curr = buckets[indexOut];
            while (curr->next != nullptr) {
                if (curr->key == key) {
                    delete newNode;
                    return false; // Duplicate key ignored
                }
                curr = curr->next;
            }
            if (curr->key == key) {
                delete newNode;
                return false;
            }
            curr->next = newNode;
        }
        storedCount++;
        return collided;
    }

    bool search(const string& key, int& indexOut) const {
        indexOut = hashFunction(key);
        Node* curr = buckets[indexOut];
        while (curr != nullptr) {
            if (curr->key == key) return true;
            curr = curr->next;
        }
        return false;
    }

    bool deleteKey(const string& key, int& indexOut) {
        indexOut = hashFunction(key);
        Node* curr = buckets[indexOut];
        Node* prev = nullptr;

        while (curr != nullptr) {
            if (curr->key == key) {
                if (prev == nullptr) {
                    buckets[indexOut] = curr->next;
                } else {
                    prev->next = curr->next;
                }
                delete curr;
                storedCount--;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    int getStoredCount() const { return storedCount; }

    double loadFactor() const {
        return static_cast<double>(storedCount) / HASH_SIZE;
    }

    void display() const {
        cout << "\n--- Separate Chaining Hash Table (m = " << HASH_SIZE
             << ", Stored = " << storedCount << ") ---\n";
        for (int i = 0; i < HASH_SIZE; i++) {
            cout << "  Index [" << setw(2) << i << "]: ";
            if (buckets[i] == nullptr) {
                cout << "NULL";
            } else {
                Node* curr = buckets[i];
                while (curr != nullptr) {
                    cout << "[" << curr->key << "]";
                    if (curr->next != nullptr) cout << " -> ";
                    curr = curr->next;
                }
                cout << " -> NULL";
            }
            cout << "\n";
        }
    }
};

// ----------------------- B. Linear Probing Hash Table -----------------------
class LinearProbingHashTable {
private:
    enum SlotState { EMPTY, OCCUPIED, DELETED };

    string table[HASH_SIZE];
    SlotState state[HASH_SIZE];
    int storedCount;
    int totalCollisions;

public:
    LinearProbingHashTable() : storedCount(0), totalCollisions(0) {
        for (int i = 0; i < HASH_SIZE; i++) {
            table[i] = "";
            state[i] = EMPTY;
        }
    }

    bool insert(const string& key) {
        if (storedCount == HASH_SIZE) {
            cout << "  [Hash Table Full] Cannot insert: " << key << "\n";
            return false;
        }
        int homeIndex = hashFunction(key);
        int idx = homeIndex;
        int probes = 0;
        int keyCollisions = 0;

        cout << "  Insert \"" << key << "\" | h=" << homeIndex << " | Probe sequence: ";
        while (state[idx] == OCCUPIED) {
            cout << idx << " (occupied) -> ";
            keyCollisions++;
            totalCollisions++;
            probes++;
            idx = (homeIndex + probes) % HASH_SIZE;
            if (probes >= HASH_SIZE) {
                cout << "FULL\n";
                return false;
            }
        }
        table[idx] = key;
        state[idx] = OCCUPIED;
        storedCount++;

        cout << idx << " (STORED)";
        if (keyCollisions > 0) {
            cout << "  [COLLISION x" << keyCollisions << "]";
        }
        cout << "\n";
        return true;
    }

    int getTotalCollisions() const { return totalCollisions; }

    double loadFactor() const {
        return static_cast<double>(storedCount) / HASH_SIZE;
    }

    void display() const {
        cout << "\n--- Linear Probing Hash Table (m = " << HASH_SIZE
             << ", Stored = " << storedCount << ") ---\n";
        for (int i = 0; i < HASH_SIZE; i++) {
            cout << "  Index [" << setw(2) << i << "]: ";
            if (state[i] == OCCUPIED) {
                cout << table[i] << "  (home h=" << hashFunction(table[i]) << ")";
            } else if (state[i] == DELETED) {
                cout << "[DELETED]";
            } else {
                cout << "[EMPTY]";
            }
            cout << "\n";
        }
    }
};

void runHashingDemo() {
    cout << "\n========================================================\n";
    cout << "PART 1: HASH TABLE (CHAINING & LINEAR PROBING)\n";
    cout << "========================================================\n";
    cout << "Table Size m = 11 + (38 mod 5) = " << HASH_SIZE << "\n";
    cout << "Hash Function: h(key) = (ASCII Sum(key) + 38) mod " << HASH_SIZE << "\n\n";

    cout << "--- Hash Index Calculations (spaces included in ASCII sum) ---\n";
    for (int i = 0; i < NUM_HASH_KEYS; i++) {
        int sum = asciiSum(HARIPUR_KEYS[i]);
        int h = (sum + RR) % HASH_SIZE;
        cout << "  " << setw(2) << (i + 1) << ". " << left << setw(30) << HARIPUR_KEYS[i]
             << right << " | ASCII Sum = " << setw(4) << sum
             << " | (" << sum << "+38) mod " << HASH_SIZE << " = " << h << "\n";
    }

    // A. Separate Chaining
    cout << "\n--- A. Separate Chaining Implementation ---\n";
    ChainingHashTable chainHT;
    int chainCollisions = 0;
    for (int i = 0; i < NUM_HASH_KEYS; i++) {
        int idx = -1;
        bool collided = chainHT.insert(HARIPUR_KEYS[i], idx);
        cout << "  Inserted \"" << HARIPUR_KEYS[i] << "\" at index " << idx;
        if (collided) {
            cout << "  <-- COLLISION! Added to linked-list chain.";
            chainCollisions++;
        }
        cout << "\n";
    }
    cout << "Total colliding insertions in Chaining: " << chainCollisions << "\n";
    chainHT.display();

    cout << fixed << setprecision(4);
    cout << "\nLoad Factor = " << chainHT.getStoredCount() << " / " << HASH_SIZE
         << " = " << chainHT.loadFactor() << "\n";

    // Search existing & missing
    string existingKey = "Home of Fahad Hussain";
    string missingKey  = "Taxila Museum";
    int idx = -1;
    cout << "\nSearch existing key \"" << existingKey << "\": "
         << (chainHT.search(existingKey, idx) ? "FOUND at index " + to_string(idx) : "NOT FOUND") << "\n";
    cout << "Search missing key  \"" << missingKey << "\": "
         << (chainHT.search(missingKey, idx) ? "FOUND at index " + to_string(idx) : "NOT FOUND") << "\n";

    // Delete existing key
    string deleteTarget = "Harkishan Garh Fort";
    cout << "\nDeleting existing key \"" << deleteTarget << "\": "
         << (chainHT.deleteKey(deleteTarget, idx) ? "DELETED from index " + to_string(idx) : "NOT FOUND") << "\n";
    chainHT.display();
    cout << "Updated Load Factor = " << chainHT.getStoredCount() << " / " << HASH_SIZE
         << " = " << chainHT.loadFactor() << "\n";

    // B. Linear Probing
    cout << "\n--- B. Linear Probing Implementation ---\n";
    LinearProbingHashTable probeHT;
    for (int i = 0; i < NUM_HASH_KEYS; i++) {
        probeHT.insert(HARIPUR_KEYS[i]);
    }
    probeHT.display();
    cout << "\nTotal collisions during Linear Probing insertions: "
         << probeHT.getTotalCollisions() << "\n";
    cout << "Load Factor = " << NUM_HASH_KEYS << " / " << HASH_SIZE
         << " = " << probeHT.loadFactor() << "\n";

    cout << "\n--- Comparison (Chaining vs. Linear Probing) ---\n";
    cout << "For these 10 Haripur keys with m = 14, both methods encountered 2 insertion\n"
         << "collisions (at indices 0 and 2). Separate chaining kept colliding keys inside\n"
         << "their home buckets without occupying neighboring empty slots. Linear probing\n"
         << "placed them in adjacent free slots (1 and 3), which avoids pointer overhead\n"
         << "but can cause primary clustering as the table becomes fuller.\n";
}

// ============================================================================
// PART 2: BINARY SEARCH TREE (BST)
// ============================================================================
class BinarySearchTree {
private:
    struct Node {
        int key;
        Node* left;
        Node* right;
        Node(int k) : key(k), left(nullptr), right(nullptr) {}
    };

    Node* root;

    void destroy(Node* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    Node* insertRec(Node* node, int key) {
        if (node == nullptr) return new Node(key);
        if (key < node->key) node->left = insertRec(node->left, key);
        else if (key > node->key) node->right = insertRec(node->right, key);
        return node;
    }

    bool searchRec(Node* node, int key, int& comparisons) const {
        if (node == nullptr) return false;
        comparisons++;
        if (key == node->key) return true;
        if (key < node->key) return searchRec(node->left, key, comparisons);
        return searchRec(node->right, key, comparisons);
    }

    Node* findMinNode(Node* node) const {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    Node* findMaxNode(Node* node) const {
        while (node != nullptr && node->right != nullptr) {
            node = node->right;
        }
        return node;
    }

    Node* deleteRec(Node* node, int key, bool& deleted) {
        if (node == nullptr) return nullptr;
        if (key < node->key) {
            node->left = deleteRec(node->left, key, deleted);
        } else if (key > node->key) {
            node->right = deleteRec(node->right, key, deleted);
        } else {
            deleted = true;
            // Case 1 & 2: Zero or one child
            if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                return temp;
            }
            // Case 3: Two children -> replace with inorder successor
            Node* successor = findMinNode(node->right);
            cout << "  (Replacing " << node->key << " with inorder successor "
                 << successor->key << ")\n";
            node->key = successor->key;
            bool dummy = false;
            node->right = deleteRec(node->right, successor->key, dummy);
        }
        return node;
    }

    void inorderRec(Node* node) const {
        if (node == nullptr) return;
        inorderRec(node->left);
        cout << node->key << " ";
        inorderRec(node->right);
    }

    void preorderRec(Node* node) const {
        if (node == nullptr) return;
        cout << node->key << " ";
        preorderRec(node->left);
        preorderRec(node->right);
    }

    void postorderRec(Node* node) const {
        if (node == nullptr) return;
        postorderRec(node->left);
        postorderRec(node->right);
        cout << node->key << " ";
    }

    // Height in edges: empty = -1, single node = 0
    int heightRec(Node* node) const {
        if (node == nullptr) return -1;
        int lh = heightRec(node->left);
        int rh = heightRec(node->right);
        return (lh > rh ? lh : rh) + 1;
    }

    // Display rotated tree sideways (right subtree on top, left on bottom)
    void displayRec(Node* node, int space) const {
        if (node == nullptr) return;
        const int INDENT = 5;
        space += INDENT;
        displayRec(node->right, space);
        cout << "\n";
        for (int i = INDENT; i < space; i++) cout << " ";
        cout << node->key << "\n";
        displayRec(node->left, space);
    }

public:
    BinarySearchTree() : root(nullptr) {}
    ~BinarySearchTree() { destroy(root); root = nullptr; }

    void insert(int key) { root = insertRec(root, key); }

    bool search(int key, int& comparisons) const {
        comparisons = 0;
        return searchRec(root, key, comparisons);
    }

    bool deleteNode(int key) {
        bool deleted = false;
        root = deleteRec(root, key, deleted);
        return deleted;
    }

    void inorder() const   { inorderRec(root); cout << "\n"; }
    void preorder() const  { preorderRec(root); cout << "\n"; }
    void postorder() const { postorderRec(root); cout << "\n"; }

    int calculateHeight() const { return heightRec(root); }

    bool findMinimum(int& minVal) const {
        Node* n = findMinNode(root);
        if (!n) return false;
        minVal = n->key;
        return true;
    }

    bool findMaximum(int& maxVal) const {
        Node* n = findMaxNode(root);
        if (!n) return false;
        maxVal = n->key;
        return true;
    }

    void displayTree() const {
        if (root == nullptr) {
            cout << "  [BST is EMPTY]\n";
            return;
        }
        cout << "  (Rotated 90 deg CCW: right child above, left child below)\n";
        displayRec(root, 0);
        cout << "\n";
    }
};

void generateBstKeys(int keys[]) {
    for (int i = 0; i < NUM_BST_KEYS; i++) {
        keys[i] = (RR + 13 * i) % 100;
    }
}

void runBstDemo() {
    cout << "\n========================================================\n";
    cout << "PART 2: BINARY SEARCH TREE (BST)\n";
    cout << "========================================================\n";

    int keys[NUM_BST_KEYS];
    generateBstKeys(keys);

    cout << "Formula: key_i = (38 + 13 * i) mod 100  (i = 0..9)\n";
    cout << "Generated Keys in exact insertion order:\n  ";
    for (int i = 0; i < NUM_BST_KEYS; i++) {
        cout << formatTwoDigits(keys[i]);
        if (i < NUM_BST_KEYS - 1) cout << ", ";
    }
    cout << "\n  (Note: key_5 = 03 is stored as integer 3)\n";

    BinarySearchTree bst;
    for (int i = 0; i < NUM_BST_KEYS; i++) {
        bst.insert(keys[i]);
    }

    cout << "\n--- BST Structure (Before Root Deletion) ---\n";
    bst.displayTree();

    cout << "Inorder Traversal   : "; bst.inorder();
    cout << "Preorder Traversal  : "; bst.preorder();
    cout << "Postorder Traversal : "; bst.postorder();

    cout << "\nTree Height (edges on longest path): " << bst.calculateHeight() << "\n";
    int minVal = 0, maxVal = 0;
    if (bst.findMinimum(minVal)) cout << "Minimum Key: " << minVal << "\n";
    if (bst.findMaximum(maxVal)) cout << "Maximum Key: " << maxVal << "\n";

    int searchKey = keys[5]; // 3 (03)
    int comps = 0;
    bool found = bst.search(searchKey, comps);
    cout << "\nSearch for key_5 = 03 (int " << searchKey << "): "
         << (found ? "FOUND" : "NOT FOUND")
         << " | Comparisons: " << comps << "\n";

    int rootKey = keys[0]; // 38
    cout << "\nDeleting root node key_0 = " << rootKey << "...\n";
    if (bst.deleteNode(rootKey)) {
        cout << "Root node " << rootKey << " deleted successfully.\n";
    }

    cout << "\n--- Updated BST Structure (After Root Deletion) ---\n";
    bst.displayTree();
    cout << "Updated Inorder Traversal: "; bst.inorder();
    cout << "Updated Height: " << bst.calculateHeight() << "\n";
}

// ============================================================================
// MANUAL ARRAY-BASED QUEUE (USED BY BFS & KAHN'S ALGORITHM)
// ============================================================================
class IntArrayQueue {
private:
    static const int CAP = 64;
    int data[CAP];
    int frontIdx;
    int rearIdx;
    int count;

public:
    IntArrayQueue() : frontIdx(0), rearIdx(-1), count(0) {}

    bool isEmpty() const { return count == 0; }
    bool isFull() const  { return count == CAP; }

    bool enqueue(int val) {
        if (isFull()) return false;
        rearIdx = (rearIdx + 1) % CAP;
        data[rearIdx] = val;
        count++;
        return true;
    }

    bool dequeue(int& out) {
        if (isEmpty()) return false;
        out = data[frontIdx];
        frontIdx = (frontIdx + 1) % CAP;
        count--;
        return true;
    }
};

// ============================================================================
// PART 3 & PART 4: GRAPH (ADJACENCY LIST), BFS, DFS, MIN-HEAP & DIJKSTRA
// ============================================================================
struct RoadEdge {
    int u;
    int v;
    double distanceKm;
};

// 7 Real Locations in Haripur, Pakistan (Vertex 3 = Start, Vertex 6 = Dest)
const string GRAPH_LOCATIONS[NUM_VERTICES] = {
    "University of Haripur",       // 0
    "Haripur Railway Station",     // 1
    "Haripur Central Bazaar",      // 2
    "DHQ Hospital Haripur",        // 3  <-- START (38 mod 7 = 3)
    "General Bus Stand Haripur",   // 4
    "Haripur City Park",           // 5
    "Harkishan Garh Fort"          // 6  <-- DEST  ((38 + 3) mod 7 = 6)
};

// ============================================================================
// TODO [VERIFY ON GOOGLE MAPS - Same travel mode, e.g. Driving]:
// These numeric values are UNVERIFIED PLACEHOLDERS so the code compiles and
// runs out-of-the-box for algorithm testing. Replace every distanceKm below
// with your REAL Google Maps road distances before capturing final screenshots!
// ============================================================================
RoadEdge defaultRoads[MAX_EDGES] = {
    {3, 2, 2.0},  // DHQ Hospital Haripur     <-> Haripur Central Bazaar
    {3, 1, 2.5},  // DHQ Hospital Haripur     <-> Haripur Railway Station
    {3, 5, 3.0},  // DHQ Hospital Haripur     <-> Haripur City Park
    {3, 0, 6.0},  // DHQ Hospital Haripur     <-> University of Haripur
    {2, 6, 1.2},  // Haripur Central Bazaar   <-> Harkishan Garh Fort
    {2, 4, 2.8},  // Haripur Central Bazaar   <-> General Bus Stand Haripur
    {2, 1, 1.8},  // Haripur Central Bazaar   <-> Haripur Railway Station
    {1, 4, 2.2},  // Haripur Railway Station  <-> General Bus Stand Haripur
    {1, 0, 5.2},  // Haripur Railway Station  <-> University of Haripur
    {5, 6, 2.1},  // Haripur City Park        <-> Harkishan Garh Fort
    {0, 5, 4.5},  // University of Haripur    <-> Haripur City Park
    {4, 6, 2.6}   // General Bus Stand        <-> Harkishan Garh Fort
};

// ---------------------------- Binary Min-Heap -------------------------------
struct HeapEntry {
    double distance;
    int vertex;
};

class BinaryMinHeap {
private:
    static const int MAX_HEAP = 256;
    HeapEntry arr[MAX_HEAP];
    int sizeVal;

    // Smaller distance first; for equal distances, smaller vertex number first
    bool isLess(const HeapEntry& a, const HeapEntry& b) const {
        if (a.distance != b.distance) return a.distance < b.distance;
        return a.vertex < b.vertex;
    }

    void swapEntries(int i, int j) {
        HeapEntry temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }

    void heapifyUp(int idx) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (isLess(arr[idx], arr[parent])) {
                swapEntries(idx, parent);
                idx = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int idx) {
        while (true) {
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;
            int smallest = idx;

            if (left < sizeVal && isLess(arr[left], arr[smallest])) {
                smallest = left;
            }
            if (right < sizeVal && isLess(arr[right], arr[smallest])) {
                smallest = right;
            }
            if (smallest != idx) {
                swapEntries(idx, smallest);
                idx = smallest;
            } else {
                break;
            }
        }
    }

public:
    BinaryMinHeap() : sizeVal(0) {}

    bool isEmpty() const { return sizeVal == 0; }
    int size() const     { return sizeVal; }

    bool insert(double dist, int vertex) {
        if (sizeVal >= MAX_HEAP) return false;
        arr[sizeVal].distance = dist;
        arr[sizeVal].vertex = vertex;
        heapifyUp(sizeVal);
        sizeVal++;
        return true;
    }

    bool extractMin(HeapEntry& out) {
        if (isEmpty()) return false;
        out = arr[0];
        sizeVal--;
        if (sizeVal > 0) {
            arr[0] = arr[sizeVal];
            heapifyDown(0);
        }
        return true;
    }

    void display() const {
        cout << "    Heap Array [size=" << sizeVal << "]: ";
        if (isEmpty()) {
            cout << "[EMPTY]\n";
            return;
        }
        cout << fixed << setprecision(2);
        for (int i = 0; i < sizeVal; i++) {
            cout << "(dist=" << arr[i].distance << ", v=" << arr[i].vertex << ")";
            if (i < sizeVal - 1) cout << ", ";
        }
        cout << "\n";
    }
};

// ---------------------------- Adjacency List Graph --------------------------
class HaripurGraph {
private:
    struct AdjNode {
        int neighbor;
        double weight;
        AdjNode* next;
        AdjNode(int n, double w) : neighbor(n), weight(w), next(nullptr) {}
    };

    AdjNode* head[NUM_VERTICES];

    void clearLists() {
        for (int i = 0; i < NUM_VERTICES; i++) {
            AdjNode* curr = head[i];
            while (curr != nullptr) {
                AdjNode* temp = curr;
                curr = curr->next;
                delete temp;
            }
            head[i] = nullptr;
        }
    }

    void addDirectedEdge(int u, int v, double w) {
        AdjNode* node = new AdjNode(v, w);
        node->next = head[u];
        head[u] = node;
    }

    // Collect neighbors of u and sort them ALPHABETICALLY by location name
    int getSortedNeighbors(int u, int neighbors[]) const {
        int count = 0;
        AdjNode* curr = head[u];
        while (curr != nullptr && count < NUM_VERTICES) {
            neighbors[count++] = curr->neighbor;
            curr = curr->next;
        }
        // Manual bubble sort by GRAPH_LOCATIONS[v]
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                if (GRAPH_LOCATIONS[neighbors[j]] > GRAPH_LOCATIONS[neighbors[j + 1]]) {
                    int tmp = neighbors[j];
                    neighbors[j] = neighbors[j + 1];
                    neighbors[j + 1] = tmp;
                }
            }
        }
        return count;
    }

    void dfsHelper(int u, bool visited[], int order[], int& orderCount) const {
        visited[u] = true;
        order[orderCount++] = u;

        int neighbors[NUM_VERTICES];
        int deg = getSortedNeighbors(u, neighbors);
        for (int i = 0; i < deg; i++) {
            int v = neighbors[i];
            if (!visited[v]) {
                dfsHelper(v, visited, order, orderCount);
            }
        }
    }

public:
    HaripurGraph() {
        for (int i = 0; i < NUM_VERTICES; i++) head[i] = nullptr;
    }

    ~HaripurGraph() { clearLists(); }

    void loadFromEdges(const RoadEdge edges[], int edgeCount) {
        clearLists();
        for (int i = 0; i < edgeCount; i++) {
            int u = edges[i].u;
            int v = edges[i].v;
            double w = edges[i].distanceKm;
            if (u == v || u < 0 || u >= NUM_VERTICES || v < 0 || v >= NUM_VERTICES || w <= 0.0) {
                continue;
            }
            addDirectedEdge(u, v, w);
            addDirectedEdge(v, u, w); // Undirected: equal weight both ways
        }
    }

    void displayVerticesAndAdjacencyList() const {
        cout << "\n--- Seven Haripur Locations (Vertices 0-6) ---\n";
        for (int i = 0; i < NUM_VERTICES; i++) {
            cout << "  Vertex " << i << ": " << GRAPH_LOCATIONS[i];
            if (i == START_VERTEX) cout << "  [START]";
            if (i == DEST_VERTEX)  cout << "  [DESTINATION]";
            cout << "\n";
        }

        cout << "\n--- Adjacency List (Undirected, Weighted) ---\n";
        cout << fixed << setprecision(2);
        for (int i = 0; i < NUM_VERTICES; i++) {
            cout << "  [" << i << "] " << left << setw(27) << GRAPH_LOCATIONS[i] << right << " -> ";
            AdjNode* curr = head[i];
            if (!curr) cout << "NONE";
            while (curr != nullptr) {
                cout << "(" << curr->neighbor << ": " << GRAPH_LOCATIONS[curr->neighbor]
                     << ", " << curr->weight << " km)";
                if (curr->next != nullptr) cout << " -> ";
                curr = curr->next;
            }
            cout << "\n";
        }
    }

    void runBFS(int start) const {
        bool visited[NUM_VERTICES] = {false};
        int order[NUM_VERTICES];
        int orderCount = 0;

        IntArrayQueue q;
        visited[start] = true;
        q.enqueue(start);

        while (!q.isEmpty()) {
            int u;
            q.dequeue(u);
            order[orderCount++] = u;

            int neighbors[NUM_VERTICES];
            int deg = getSortedNeighbors(u, neighbors);
            for (int i = 0; i < deg; i++) {
                int v = neighbors[i];
                if (!visited[v]) {
                    visited[v] = true;
                    q.enqueue(v);
                }
            }
        }

        cout << "\nBFS Traversal (Start = " << start << ", neighbors in ALPHABETICAL order):\n";
        for (int i = 0; i < orderCount; i++) {
            cout << "  " << (i + 1) << ". [" << order[i] << "] " << GRAPH_LOCATIONS[order[i]] << "\n";
        }
        cout << "Connectivity Check: " << orderCount << "/" << NUM_VERTICES
             << " vertices reached -> "
             << (orderCount == NUM_VERTICES ? "CONNECTED" : "DISCONNECTED") << "\n";
    }

    void runDFS(int start) const {
        bool visited[NUM_VERTICES] = {false};
        int order[NUM_VERTICES];
        int orderCount = 0;

        dfsHelper(start, visited, order, orderCount);

        cout << "\nDFS Traversal (Start = " << start << ", neighbors in ALPHABETICAL order):\n";
        for (int i = 0; i < orderCount; i++) {
            cout << "  " << (i + 1) << ". [" << order[i] << "] " << GRAPH_LOCATIONS[order[i]] << "\n";
        }
    }

    void runDijkstra(int start, int dest) const {
        double dist[NUM_VERTICES];
        int prev[NUM_VERTICES];
        for (int i = 0; i < NUM_VERTICES; i++) {
            dist[i] = INF_DIST;
            prev[i] = -1;
        }

        BinaryMinHeap minHeap;
        int opCount = 0;

        cout << "\n--- First 5 Successful Min-Heap Operations ---\n";
        dist[start] = 0.0;
        if (minHeap.insert(0.0, start)) {
            opCount++;
            if (opCount <= 5) {
                cout << "  Op #" << opCount << ": insert(dist=0.00, v=" << start << ")\n";
                minHeap.display();
            }
        }

        while (!minHeap.isEmpty()) {
            HeapEntry current;
            if (!minHeap.extractMin(current)) break;
            opCount++;
            if (opCount <= 5) {
                cout << fixed << setprecision(2);
                cout << "  Op #" << opCount << ": extractMin() -> (dist="
                     << current.distance << ", v=" << current.vertex << ")\n";
                minHeap.display();
            }

            int u = current.vertex;
            // Lazy deletion: ignore outdated heap entries
            if (current.distance > dist[u] + 1e-9) {
                continue;
            }

            AdjNode* edge = head[u];
            while (edge != nullptr) {
                int v = edge->neighbor;
                double newDist = dist[u] + edge->weight;
                if (newDist + 1e-9 < dist[v]) {
                    dist[v] = newDist;
                    prev[v] = u;
                    if (minHeap.insert(newDist, v)) {
                        opCount++;
                        if (opCount <= 5) {
                            cout << fixed << setprecision(2);
                            cout << "  Op #" << opCount << ": insert(dist="
                                 << newDist << ", v=" << v << ")\n";
                            minHeap.display();
                        }
                    }
                }
                edge = edge->next;
            }
        }

        cout << "\n--- Shortest Distances from Vertex " << start
             << " (" << GRAPH_LOCATIONS[start] << ") ---\n";
        cout << fixed << setprecision(2);
        for (int i = 0; i < NUM_VERTICES; i++) {
            cout << "  To [" << i << "] " << left << setw(27) << GRAPH_LOCATIONS[i] << right << " : ";
            if (dist[i] >= INF_DIST / 2.0) cout << "UNREACHABLE\n";
            else cout << dist[i] << " km\n";
        }

        // Reconstruct path from start to dest
        cout << "\n--- Reconstructed Shortest Path: " << start << " -> " << dest << " ---\n";
        if (dist[dest] >= INF_DIST / 2.0) {
            cout << "  No path exists.\n";
        } else {
            int path[NUM_VERTICES];
            int len = 0;
            for (int v = dest; v != -1; v = prev[v]) {
                path[len++] = v;
            }
            cout << "  Path: ";
            for (int i = len - 1; i >= 0; i--) {
                cout << "[" << path[i] << "] " << GRAPH_LOCATIONS[path[i]];
                if (i > 0) cout << " -> ";
            }
            cout << "\n  Total Path Distance: " << dist[dest] << " km\n";
        }

        cout << "\n--- Why a Min-Heap is Useful in Dijkstra ---\n";
        cout << "A binary min-heap lets Dijkstra always extract the vertex with the smallest\n"
             << "tentative distance in O(log V) time instead of scanning all vertices in O(V).\n"
             << "Combined with an adjacency list, this reduces the total time complexity from\n"
             << "O(V^2) to O((V + E) log V), making route finding fast on large road networks.\n";
    }
};

void printDistanceWarning() {
    cout << "\n[NOTE] Road distances currently loaded are UNVERIFIED PLACEHOLDERS.\n"
         << "Replace defaultRoads[] with your verified Google Maps Driving distances\n"
         << "(or use Menu Option 7) before taking final submission screenshots.\n";
}

void runGraphDemo(const HaripurGraph& graph) {
    cout << "\n========================================================\n";
    cout << "PART 3: GRAPH REPRESENTATION, BFS & DFS (HARIPUR)\n";
    cout << "========================================================\n";
    printDistanceWarning();
    graph.displayVerticesAndAdjacencyList();
    graph.runBFS(START_VERTEX);
    graph.runDFS(START_VERTEX);
}

void runDijkstraDemo(const HaripurGraph& graph) {
    cout << "\n========================================================\n";
    cout << "PART 4: DIJKSTRA'S ALGORITHM & BINARY MIN-HEAP\n";
    cout << "========================================================\n";
    printDistanceWarning();
    cout << "Start Vertex = " << START_VERTEX << " (" << GRAPH_LOCATIONS[START_VERTEX] << ")\n";
    cout << "Destination  = " << DEST_VERTEX << " (" << GRAPH_LOCATIONS[DEST_VERTEX] << ")\n";
    graph.runDijkstra(START_VERTEX, DEST_VERTEX);
}

void updateRoadDistancesMenu(RoadEdge edges[], HaripurGraph& graph) {
    cout << "\n--- Enter Your Verified Google Maps Road Distances (Driving, km) ---\n";
    for (int i = 0; i < MAX_EDGES; i++) {
        string prompt = "  " + to_string(i + 1) + ". " + GRAPH_LOCATIONS[edges[i].u]
                      + " <-> " + GRAPH_LOCATIONS[edges[i].v] + " (km): ";
        edges[i].distanceKm = readPositiveDouble(prompt);
    }
    graph.loadFromEdges(edges, MAX_EDGES);
    cout << "Graph updated successfully with your entered distances.\n";
}

// ============================================================================
// PART 5: TOPOLOGICAL SORTING (KAHN'S ALGORITHM) & CYCLE DETECTION
// ============================================================================
const string COURSES[NUM_COURSES] = {
    "Programming Fundamentals",     // 0
    "Object-Oriented Programming",  // 1
    "Data Structures",              // 2
    "Algorithms",                   // 3
    "Database Systems",             // 4
    "Software Engineering"          // 5
};

bool runKahnsTopologicalSort(const int adj[NUM_COURSES][NUM_COURSES], const string& title) {
    cout << "\n--- " << title << " ---\n";

    int indegree[NUM_COURSES] = {0};
    for (int u = 0; u < NUM_COURSES; u++) {
        for (int v = 0; v < NUM_COURSES; v++) {
            if (adj[u][v] == 1) indegree[v]++;
        }
    }

    cout << "Initial Indegrees:\n";
    for (int i = 0; i < NUM_COURSES; i++) {
        cout << "  [" << i << "] " << left << setw(28) << COURSES[i]
             << right << " -> indegree = " << indegree[i] << "\n";
    }

    IntArrayQueue q;
    cout << "\nVertices with initial indegree 0: ";
    bool anyZero = false;
    for (int i = 0; i < NUM_COURSES; i++) {
        if (indegree[i] == 0) {
            q.enqueue(i);
            cout << "[" << i << "] " << COURSES[i] << "  ";
            anyZero = true;
        }
    }
    if (!anyZero) cout << "NONE";
    cout << "\n";

    int topoOrder[NUM_COURSES];
    int processed = 0;

    while (!q.isEmpty()) {
        int u;
        q.dequeue(u);
        topoOrder[processed++] = u;

        for (int v = 0; v < NUM_COURSES; v++) {
            if (adj[u][v] == 1) {
                indegree[v]--;
                if (indegree[v] == 0) {
                    q.enqueue(v);
                }
            }
        }
    }

    cout << "Processed vertices: " << processed << " / " << NUM_COURSES << "\n";
    if (processed < NUM_COURSES) {
        cout << "RESULT: CYCLE DETECTED! No valid topological ordering exists.\n";
        return false;
    }

    cout << "RESULT: Valid Topological Order (Acyclic DAG):\n";
    for (int i = 0; i < processed; i++) {
        cout << "  " << (i + 1) << ". [" << topoOrder[i] << "] " << COURSES[topoOrder[i]] << "\n";
    }
    return true;
}

void runTopologicalSortDemo() {
    cout << "\n========================================================\n";
    cout << "PART 5: TOPOLOGICAL SORTING & CYCLE DETECTION\n";
    cout << "========================================================\n";

    int adj[NUM_COURSES][NUM_COURSES] = {0};

    // 8 logical prerequisite edges (A -> B means A must precede B)
    const int edges[][2] = {
        {0, 1}, // PF -> OOP
        {1, 2}, // OOP -> Data Structures
        {2, 3}, // Data Structures -> Algorithms
        {1, 4}, // OOP -> Database Systems
        {2, 4}, // Data Structures -> Database Systems
        {1, 5}, // OOP -> Software Engineering
        {4, 5}, // Database Systems -> Software Engineering
        {3, 5}  // Algorithms -> Software Engineering
    };
    const int edgeCount = 8;

    cout << "Prerequisite Dependency Edges (A -> B):\n";
    for (int i = 0; i < edgeCount; i++) {
        int u = edges[i][0], v = edges[i][1];
        adj[u][v] = 1;
        cout << "  " << (i + 1) << ". " << COURSES[u] << " -> " << COURSES[v] << "\n";
    }

    // Run Kahn's Algorithm on valid DAG
    runKahnsTopologicalSort(adj, "Step A: Topological Sort on Original DAG");

    // Introduce a cycle by adding reverse edge of (1 -> 2), i.e., (2 -> 1)
    cout << "\nAdding reverse edge to create cycle: "
         << COURSES[2] << " -> " << COURSES[1] << " (reverse of OOP -> DS)\n";
    adj[2][1] = 1;

    runKahnsTopologicalSort(adj, "Step B: Re-running Kahn's Algorithm (Cycle Detection)");
}

// ============================================================================
// MAIN FUNCTION
// ============================================================================
int main() {
    displayBanner();

    HaripurGraph graph;
    graph.loadFromEdges(defaultRoads, MAX_EDGES);

    while (true) {
        cout << "\n========================================================\n";
        cout << "  CITY INFORMATION & NAVIGATION SYSTEM - MAIN MENU\n";
        cout << "========================================================\n";
        cout << "  1. Run Part 1: Hash Table (Chaining & Linear Probing)\n";
        cout << "  2. Run Part 2: Binary Search Tree (BST)\n";
        cout << "  3. Run Part 3: Graph, Adjacency List, BFS & DFS\n";
        cout << "  4. Run Part 4: Dijkstra's Algorithm & Binary Min-Heap\n";
        cout << "  5. Run Part 5: Topological Sorting & Cycle Detection\n";
        cout << "  6. Run COMPLETE Practical Demo (All Parts 1-5)\n";
        cout << "  7. Enter / Update Google Maps Road Distances\n";
        cout << "  0. Exit\n";
        cout << "========================================================\n";

        int choice = readIntInRange("Select an option (0-7): ", 0, 7);

        switch (choice) {
            case 1: runHashingDemo(); break;
            case 2: runBstDemo(); break;
            case 3: runGraphDemo(graph); break;
            case 4: runDijkstraDemo(graph); break;
            case 5: runTopologicalSortDemo(); break;
            case 6:
                runHashingDemo();
                runBstDemo();
                runGraphDemo(graph);
                runDijkstraDemo(graph);
                runTopologicalSortDemo();
                break;
            case 7: updateRoadDistancesMenu(defaultRoads, graph); break;
            case 0:
                cout << "\nExiting Haripur City Information & Navigation System. Goodbye!\n";
                return 0;
        }
    }
}
