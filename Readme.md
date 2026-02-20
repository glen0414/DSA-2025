# NTU CSIE: Data Structures and Algorithms (DSA) - Full Implementation Lab

This repository documents my comprehensive work in the Data Structures and Algorithms course at NTU (Spring 2025). It includes solutions to complex algorithmic challenges, focusing on time/space complexity optimization and the design of robust data structures.

## 🧩 Complete Programming Assignments

### Homework 1: Memory & Multiset Optimization
- **XOR Linked List (P3):** Developed a space-efficient doubly linked list that stores bidirectional addresses in a single field using the **XOR operation**. Achieved $O(1)$ operations and constant-time list reversal.
- **Diamond Set Arrangement (P4):** Implemented a specialized data structure for maintaining an integer multiset, supporting range removals and rank-based value updates for up to $10^6$ operations.

### Homework 2: Heaps & Tree Simulations
- **Despair Sans Absolution (P3):** Engineered a **Min-Max Heap** to support both `RemoveMin` and `RemoveMax` in $O(\log N)$ time. Adhered to a strict **16,384 KB memory limit** for large datasets.
- **Dock Spot Arboretum (P4):** Simulated dynamic parking patterns and bike relocation on a weighted tree structure, optimizing path-based travel time calculations.

### Homework 3: Graphs & Persistent States
- **Dusty Scholar's Abyss (P3):** Built a linear-time graph analyzer using **DFS tree properties** to identify **Articulation Points, Bridges, and Biconnected Components (BCC)**.
- **Device Symptom Aggregation (P4):** Developed a viral ecosystem simulator featuring a **Revertible Disjoint Set Union (DSU)**. Utilized a **Modification Stack** to record pointer changes, enabling **$O(1)$ state rollbacks** for historical simulation states.

## 📊 Core Competencies
- **Algorithm Design:** DFS/BFS, Graph Theory, Amortized Analysis, State Management.
- **Data Structures:** Min-Max Heaps, XOR Lists, Revertible DSU, Multiset Structures.
- **Problem Solving:** Optimizing for large-scale constraints ($N, Q \approx 5 \times 10^5$).

## 🛠 Tech Stack
- **Language:** C (C11 Standard)
- **Compiler:** `gcc -O2 -std=c11`
- **Environment:** Linux (Ubuntu)
