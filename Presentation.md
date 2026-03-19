# Scientific Conference Organization Tool — Presentation Script

## 0. Introduction

**What we built:** A tool that automatically assigns reviewers to paper submissions for a scientific conference, using a Max-Flow algorithm to guarantee each paper gets the required number of expert reviewers.

**The core challenge:** Given N submissions and M reviewers, each with domain expertise, assign reviews so that:
- Every submission gets at least `MinReviewsPerSubmission` reviewers.
- No reviewer is assigned more than `MaxReviewsPerReviewer` submissions.
- A reviewer may only review a submission if their expertise matches the submission's topic.

This is not a trivial scheduling problem — it is a **bipartite matching with capacities**, which maps exactly to a **Max-Flow** problem.

---

## 1. Problem Modelling — The Flow Network (T2.1)

### Why Max-Flow?

The assignment constraints have the same structure as a flow network:
- Submissions *demand* a certain number of reviews → supply at the source.
- Reviewers *supply* up to a maximum number of reviews → capacity at the sink.
- Domain compatibility controls which reviewer-submission pairs are even possible → middle edges.

### Network Construction (GenerateAssignments = 1 — Primary Domains Only)

```
         [cap = MinReviewsPerSubmission]       [cap = 1, only if domains match]     [cap = MaxReviewsPerReviewer]
Source  ────────────────────────────────>  sub_i  ──────────────────────────────>  rev_j  ──────────────────────>  Sink
```

More precisely:

| Edge | Capacity | Condition |
|------|----------|-----------|
| Source → sub_i | MinReviewsPerSubmission | Always |
| sub_i → rev_j | 1 | submission.primaryTopic == reviewer.primaryExpertise |
| rev_j → Sink | MaxReviewsPerReviewer | Always |

**Total nodes:** 2 (source + sink) + N (submissions) + M (reviewers) = N + M + 2

**Total edges:** N (source edges) + M (sink edges) + up to N×M (middle edges, only domain-matched pairs)

### When is the assignment complete?

The assignment is **fully satisfied** when:

```
max_flow == N × MinReviewsPerSubmission
```

This check works because each submission has its **own individual source edge**, capped at `MinReviewsPerSubmission`. Since all flow entering `sub_i` must pass through that edge, it is impossible for one submission to "steal" capacity from another:

```
flow(sub_i) ≤ MinReviewsPerSubmission   for every i
total_flow  = Σ flow(sub_i)             ≤ N × MinReviewsPerSubmission
```

If `total_flow == N × MinReviewsPerSubmission`, every term must equal exactly `MinReviewsPerSubmission` — all source edges are saturated, every submission is fully covered.

This would **not** hold if a single source edge fed all submissions with capacity `N × MinReviewsPerSubmission` — in that case, flow could distribute unevenly (one submission over-covered, another under-covered) while still reaching the total. Separate per-submission edges prevent this.

Every unit of flow represents exactly one valid reviewer-submission assignment.

### Example (from project spec, dataset1)

```
Submissions:
  31 — primary topic 3
  87 — primary topic 1

Reviewers:
  1 — primary expertise 3
  2 — primary expertise 1

MinReviewsPerSubmission = 5,  MaxReviewsPerReviewer = 4
```

Network edges:
```
Source → sub_31  (cap 5)      Source → sub_87  (cap 5)
sub_31 → rev_1   (cap 1)      sub_87 → rev_2   (cap 1)
rev_1  → Sink    (cap 4)      rev_2  → Sink     (cap 4)
```

Max-flow = 2 (one assignment per reviewer, each reviewer has only one compatible submission).
Required = 10. Assignment is **incomplete** — missing reviews are reported.

---

## 2. The Algorithm — Edmonds-Karp

We use **Edmonds-Karp**, a specific implementation of Ford-Fulkerson that finds augmenting paths using **BFS** (shortest path in terms of number of edges).

### Ford-Fulkerson concept

1. Find any path from Source to Sink in the **residual graph** with available capacity.
2. Push as much flow as possible along that path (bottleneck = minimum edge capacity on path).
3. Update residual capacities (forward edge decreases, backward edge increases).
4. Repeat until no augmenting path exists.

### Why BFS instead of DFS?

- DFS (plain Ford-Fulkerson) can take O(max_flow × E) iterations in the worst case — can be exponential.
- BFS guarantees shortest augmenting paths → **Edmonds-Karp converges in O(V × E) augmentations**.
- Total complexity: **O(V × E²)**

### Residual graph

Every forward edge `u → v (cap c, flow f)` generates:
- A **forward residual edge** `u → v` with remaining capacity `c - f`
- A **backward residual edge** `v → u` with capacity `f` (allows "undoing" previous assignments)

The backward edges are what makes the algorithm optimal — they let it correct earlier suboptimal choices.

---

## 3. Interpreting Results — Partial Assignments

When `max_flow < N × MinReviewsPerSubmission`, some submissions are under-reviewed.

For each submission `sub_i`, the flow passing through it equals the number of reviews assigned. The shortfall is:

```
missing_i = MinReviewsPerSubmission - flow_through(sub_i)
```

We report:
- **Assigned pairs** (what was successfully matched) — `#SubmissionId, ReviewerId, Match`
- **Missing reviews** per under-reviewed submission — `#SubmissionId, Domain, MissingReviews`

Both sections appear in the same output file. The `Match` column records the domain number on which the pair matched.

---

## 4. Risk Analysis K=1 (T2.2)

### The question

> Which single reviewer, if they fail to do their assignments, makes it impossible to achieve a full review assignment?

### Algorithm

1. Run the base assignment → obtain `required_flow = N × MinReviewsPerSubmission`.
2. For each reviewer `r`:
   a. **Disable** `r`: set capacity of edge `rev_r → Sink` to 0.
   b. **Reset** all flow values to 0 on every edge (including reverse edges).
   c. **Re-run** Edmonds-Karp on the now-modified graph.
   d. If `achieved_flow < required_flow` → reviewer `r` is **risky**.
   e. **Re-enable** `r`: restore capacity of `rev_r → Sink` to `MaxReviewsPerReviewer`.
3. Report sorted list of risky reviewer IDs under `#Risk Analysis: 1`.

### Complexity

- Base run: O(V × E²)
- Per reviewer: O(V × E²)
- Total: **O(M × V × E²)** where M = number of reviewers

### Intuition

A reviewer is risky when they are the **sole bridge** between some set of submissions and the required flow. If domain expertise is concentrated (e.g., only one reviewer knows topic 5), removing them leaves those submissions unreviewed.

### Non-trivial example

```
Submissions: A (topic 1), B (topic 1)
Reviewers:   1 (topic 1), 2 (topic 1)
MinReviews = 2, MaxPerReviewer = 1
```
Both reviewers are risky — removing either one leaves one submission with only 1 review instead of 2.

---

## 5. Risk Analysis K > 1 (T2.3 — Outline Only)

### The question

> Which group of K reviewers, if absent simultaneously, makes full assignment impossible?

### Why it's harder

For K=1 we try M individual removals. For K=2 we would need to try **C(M, 2) = M(M-1)/2** pairs, for K=3 it's C(M,3), and so on. In general the brute-force approach is **O(C(M, K) × V × E²)**, which grows exponentially with K.

### Better approach — Minimum Vertex Cut

The problem can be rephrased as: *find a set of K reviewer-nodes whose removal disconnects enough flow from source to sink.*

This is related to the **minimum vertex cut** problem:
1. **Node splitting**: replace each reviewer node `r` with two nodes `r_in` and `r_out`, connected by an internal edge of capacity 1.
2. Run max-flow on this split graph — the minimum cut corresponds to the minimum set of reviewers to remove.
3. If the min cut ≤ K, the cut reviewers are collectively risky.

**Finding the minimum cut:** by the max-flow min-cut theorem, the maximum flow equals the minimum cut capacity. So one run of Edmonds-Karp on the split graph identifies the minimum risky group — **O(V × E²)**.

**Enumerating all risky sets of size exactly K** remains exponential. In practice, only the minimum cut (smallest risky group) is typically reported.

### Complexity summary

| Approach | Complexity |
|----------|------------|
| Brute force (all K-subsets) | O(C(M,K) × V × E²) |
| Minimum cut (smallest risky group) | O(V × E²) on node-split graph |

---

## 6. General Formulation — Secondary Domains (T2.4 — Outline Only)

### What changes

In T2.4 (GenerateAssignments = 3), all four domain combinations are considered:

| Submission domain | Reviewer domain |
|-------------------|-----------------|
| Primary | Primary |
| Primary | Secondary |
| Secondary | Primary |
| Secondary | Secondary |

This is the most general assignment variant. A reviewer can review a submission if **any** of their domain fields matches **any** of the submission's domain fields.

### Network modification

The graph structure is identical to T2.1, but we add more middle edges:

```
sub_i → rev_j   capacity = 1   if ANY of:
    submission.primaryTopic   == reviewer.primaryExpertise
    submission.primaryTopic   == reviewer.secondaryExpertise   (if defined)
    submission.secondaryTopic == reviewer.primaryExpertise     (if defined)
    submission.secondaryTopic == reviewer.secondaryExpertise   (if both defined)
```

Note: a submission-reviewer pair still gets **at most one edge** (capacity 1), even if multiple domain combinations match.

### Why it's more complex

- More edges → potentially much larger residual graph.
- The optimal assignment may prefer some domain combinations over others (e.g., primary-primary is a stronger match than secondary-secondary). Pure max-flow does not express preferences — it only maximises total flow.
- Extending the model to express preference weights would require **min-cost max-flow**, a significantly harder problem.

### Complexity

Same algorithm (Edmonds-Karp), but with up to 4× more middle edges:
- **O(V × E²)** where E now includes all four domain-pair edge types.
- In the densest case, E ≈ N×M (all domain combinations match), so complexity ≈ O((N+M) × (N×M)²).

---

## 7. Implemented Variant — GenerateAssignments = 2

This is the variant we implement in addition to T2.1. It extends T2.1 by also allowing the **secondary submission domain** to match the **reviewer's primary expertise**:

```
sub_i → rev_j   capacity = 1   if:
    submission.primaryTopic   == reviewer.primaryExpertise   (T2.1 edges)
    OR
    submission.secondaryTopic == reviewer.primaryExpertise   (added for value=2)
```

Reviewer secondary expertise is **not used** in this variant.

The `matchedDomain` recorded in the output is whichever submission domain created the matched edge.

This falls between T2.1 (primary only) and the full T2.4, and is fully implementable with the same Edmonds-Karp algorithm — just a richer graph.

---

## 8. Complexity Summary

| Task | Algorithm | Complexity |
|------|-----------|------------|
| T2.1 — Assignment (primary domains) | Edmonds-Karp | O(V × E²) |
| T2.1 ext — Assignment (+ secondary submission domain) | Edmonds-Karp (more edges) | O(V × E²) |
| T2.2 — Risk analysis K=1 | M × Edmonds-Karp | O(M × V × E²) |
| T2.3 — Risk analysis K>1 (min cut) | Edmonds-Karp on split graph | O(V × E²) |
| T2.3 — Risk analysis K>1 (all K-sets) | Brute force | O(C(M,K) × V × E²) |
| T2.4 — General (all domain combos) | Edmonds-Karp (denser graph) | O(V × E²) |

Where: V = N + M + 2,  E ≤ N + M + N×M

---

## 9. Key Design Choices

| Choice | Reason |
|--------|--------|
| `Graph<NodeInfo>` instead of `Graph<int>` | Allows the node to carry its type (SOURCE/SINK/SUBMISSION/REVIEWER) and original ID, avoiding parallel index arrays |
| Static `DataParser` class | CSV parsing is a pure function with no state — a static class communicates this clearly |
| `matchedDomain` stored on edge at build time | During `extractResults` the edge's original domain cannot be reconstructed from IDs alone when secondary domains are involved |
| BFS augmenting paths (Edmonds-Karp) | Guarantees polynomial O(V × E²) bound; DFS (plain Ford-Fulkerson) can cycle on fractional capacities |
| Risk analysis resets all flow before each re-run | Reusing a partial flow from a previous run could pollute results when a reviewer is disabled |
| Risk section appended to the same output file | Spec says "the order of sections in the output file is immaterial" — one file simplifies the interface |