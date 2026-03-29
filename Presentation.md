# Scientific Conference Organization Tool
## Reviewer-Submission Assignment via Max-Flow
### Design of Algorithms (DA) — L.EIC016

### MarkDown file version of PowerPoint Presentation
---

## Introduction & The Core Challenge

### What we built
- A tool that automatically assigns reviewers to paper submissions for a scientific conference using a **Max-Flow algorithm**

### Main constraints
- Every submission gets at least *MinReviewsPerSubmission* reviewers
- No reviewer exceeds *MaxReviewsPerReviewer* submissions
- Reviewer expertise must match submission topic

This is a problem that can easily be solved by a Max-Flow algorithm, as explained in the next slide

---

## Problem Modelling — The Flow Network

### Why Max-Flow?
- Submissions need reviews → supply at source
- Reviewers provide capacity → capacity at sink
- Domain/expertise compatibility → middle edges

---

## Graph Structure

### Vertex
- Source
- Sink
- Submissions
- Reviewers

Total nodes: 1 (source) + |Submissions| + |Reviewers| + 1 (sink)

### Edges
- Source → Submission : capacity = MinReviewsPerSubmission
- Submission → Reviewer : capacity = 1
- Reviewer → Sink : capacity = MaxReviewsPerReviewer
- No edge can exist between any 2 submissions
- No edge can exist between any 2 reviewers
- (Bipartite graph structure)

Total edges: |Submissions| + |Reviewers| + |Middle edges|

---

## Graph.h file modification

### Split file:
The core logic was split between 3 classes: **Edge.h**, **Vertex.h** and **Graph.h**

### New logic:

**Edge setWeight(double w):** sets edge Weight
**Graph – addResidualEdge():** automatic reverse edge
**Edge Constructor:** flow initialized to 0
**Graph - ~Graph():** graph destructor memory leak fixed


---

## The Theoretical Base Algorithm — Edmonds-Karp

### Ford-Fulkerson Concept
- Find augmenting path on every iteration, from Source to Sink, in **residual graph** with available capacity
- Push max flow along path: max flow = min(capacity - flow) of all edges in residual graph
- Update residual capacities (forward decreases, backward increases)
- Repeat until no augmenting path exists

**Edmonds-Karp** is based on the **Ford-Fulkerson** concept and uses **BFS** instead of **DFS** to find the augmenting paths on every iteration

### BFS vs DFS?
- DFS: O(max_flow × E) — overall complexity can be **exponential**
- BFS guarantees shortest augmenting paths → **O(V × E) augmentations, each taking O(E)**

**Total complexity: O(V × E²)**

---

## The Theoretical Base Algorithm — Edmonds-Karp

"BFS guarantees shortest augmenting paths → **O(V × E) augmentations, each taking O(E)**". Why?!

BFS always finds the shortest path from source to sink. If an edge is completely filled, it disappears from residual graph, and may only appear if flow comes backwards from it.

That means that there was a path with distance > previous + 2 created.

Since in a graph the max distance between 2 vertices is |V|, there can be at most (V/2) iterations, meaning O(V) for every edge → O(E). Therefore, O(V × E) augmentations, each taking O(E)

---

## Residual Graph & Completeness Check

### Residual Graph
- Forward edge u → v (cap c, flow f): residual = **c - f**
- Backward edge v → u: capacity = **f** (allows "undoing" prior choices)
- Backward edges make the algorithm **optimal**

### When Is the Assignment Complete?
- Fully satisfied when: **max_flow == N × MinReviewsPerSubmission**
- Each sub has its own source edge (cap = MinReviews) → no sub can "steal" from another
- If total = N × MinReviews, every source edge is saturated → all submissions covered

Each unit of flow = **one valid reviewer-submission assignment**

---

## Risk Analysis — K = 1 (T2.2)

### The Question:
If a single reviewer went missing, would the assignment still be possible?

### Algorithm – Primary only and no assignment output needed

Assumes "Basic Formulation" as only primary → primary connections

- Group submissions by primary topic → compute **required** per domain
- Group reviewers by primary topic → compute **TotalReviewerCapacity** per domain
- For each domain D: check if (**TotalReviewerCapacity** - **MaxReviewsPerReviewer**) < **required**
- If true → all reviewers for that domain are **risky**

**Complexity** Per domain: O(1) | Total: **O(D + R log R)**
O(D) for domain checks, O(R log R) for sorting the final risky reviewer output

---

## Risk Analysis — K = 1 (T2.2)

### Algorithm – Assignment Output needed and Secondary connections possible

This algorithm's time complexity is much higher than previous, but it is the only way we encountered to tackle the problem when considering secondary domains, as well as an assignment output.

The algorithm is simple: for every reviewer there is, if we disable them (remove their vertex) and run Edmonds-Karp (T2.1), if Max-Flow isn't enough, then they can't be removed.

In that case, they are **risky** and should be added to the list of risky reviewers

**Complexity O(R × V × E²)**

---

## Risk Analysis — K > 1 (T2.3 Outline)

### The Challenge
- Which group of K reviewers, if absent simultaneously, makes the assignment completion impossible?

---

## Risk Analysis — K > 1 (T2.3 Outline)

### Brute Force Approach
- Try all subsets of size K of the reviewer group → **grows exponential with K**
- Considering there would be |M|C_k groups, this algorithm's complexity would be **O(|M|C_k × V × E²)**
- Because for each group, there would be O(k) work to disable reviewers + O(V × E²) to run Edmonds-Karp, totaling O(V × E²) for every group

This is the necessary approach if secondary domains of submissions (or reviewers) are to be considered.

---

## Risk Analysis — K > 1 (T2.3 Outline)

### Possibly Better Approach

**Notes:** In this approach, we are once again considering that "Basic Formulation" means there are only being considered primary to primary edges, as discussed in class.

In this case, we can once again take advantage of counting max possible assignments, like in T2.2.

- Group submissions by primary topic → compute **required** per domain
- Group reviewers by primary topic → compute **TotalReviewerCapacity** per domain
- For each domain D: check if (**TotalReviewerCapacity** - (**K × MaxReviewsPerReviewer**)) < **required**
- If true → any group of K reviewers for that domain is **risky**

**Complexity** Per domain: O(1) | Total: **O(D + R log R)**
O(D) for domain checks, O(R log R) for sorting the risky reviewers

---

## Domain Variants — T2.4

### T2.4 General — Primaries and Secondaries considered
- Up to **4× more edges** — still at most one edge per pair (capacity = 1)
- This means that the process of creating the graph is a bit harder, although not changing complexity

### Interpretations of the problem's wording:
- There is no difference between Primary→Primary and Secondary→Secondary
- There IS a difference

Considering the "no difference" interpretation, our proposed algorithm is the same as T2.1, meaning a simple Max-Flow algorithm, just in a more complex graph.

This approach's complexity is: **O(V × E²)**

---

## Domain Variants — T2.4

### T2.4 General – Preference approach

In this approach, we would try to implement an algorithm where the edges created are weighted, in an approach similar to:

- PrimaryExpertise → PrimaryDomain: Weight = 0
- PrimaryExpertise → SecondaryDomain: Weight = 1
- SecondaryExpertise → PrimaryDomain: Weight = 1
- SecondaryExpertise → SecondaryDomain: Weight = 2

Our proposed solution will prioritise solutions with better Domain/Expertise matches

---

## Domain Variants — T2.4

### T2.4 General – Preference approach

**Algorithm** — Successive Shortest Paths with Potentials

Since the distance will always be 3, we will find the lowest costing path (better Domain/Expertise match) first

1. Run Bellman-Ford once to store initial potentials – **O(V × E)**
2. Reweight edges using potentials; all costs become ≥ 0 – **O(E)**
3. Run Dijkstra to find cheapest augmenting path – **O(E × log V)**
4. If no path exists: stop
5. Push flow along path **O(V)**
6. Update potentials – **O(V)**
7. Repeat from step 2 – **O(|Submissions| × MinReviewsPerSubmission)**

**Complexity: O(V × E log V × |Submissions| × MinReviewsPerSubmission)**

---

## Complexity Summary

| Task | Algorithm | Complexity                                                 |
|------|-----------|------------------------------------------------------------|
| T2.1 — Primary domains | Edmonds-Karp | O(V × E²)                                                  |
| T2.1 ext — + Secondary sub | Edmonds-Karp (more edges) | O(V × E²)                                                  |
| T2.2 — Risk K=1 | Domain-capacity check | O(D + R log R)                                             |
| T2.3 — Risk K>1 (primary domains) | Domain-capacity check | O(D + R log R)                                             |
| T2.3 — Risk K>1 (all sets) | Brute force | O(\|M\|C_k × V × E²)                                       |
| T2.4 — Preference (weighted) | Successive Shortest Paths | O(V × E log V × \|Submissions\| × MinReviewsPerSubmission) |

---

## Key Design Choices

### Graph Class
- **Graph\<NodeInfo\>** instead of Graph\<int\> — node carries type (SOURCE / SINK / SUBMISSION / REVIEWER) and original ID
- **matchedDomain on edge** — needed when secondary domains are involved
- **BFS augmenting paths** — guarantees polynomial O(V × E²); DFS can cycle

### Implementation
- **Static DataParser** — CSV parsing as a pure function; rejects inconsistent input with error summary
- **Full flow reset per risk test** — reusing partial flow could pollute results
- **Batch mode (myProg -b)** — CLI + interactive menu; single output file with risk section appended
- **Doxygen documentation** — all functions annotated with time complexity

---

## Thank You

Questions?

Design of Algorithms — Spring 2026