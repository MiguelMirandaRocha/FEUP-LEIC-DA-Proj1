# Design Choice: Graph Node Type (`Graph<T>` — what should `T` be?)

## Question

What should `T` be in `Graph<T>` for the flow network? Each `Vertex<T>` needs an info value to identify the node (source, sink, submission, reviewer).

## Option A — plain `int`

Nodes are identified by a plain integer ID with a documented encoding convention:

```
node 0          → source
node 1          → sink
node 2…N+1      → submission[i]  (offset 2)
node N+2…N+M+1  → reviewer[j]   (offset N+2)
```

- Matches class exercises (`myGraph.addVertex(i)`)
- After max-flow, decode with arithmetic: `if (id >= N+2) reviewerOrigId = id - (N+2)`
- Downside: encoding is implicit; readers need to know the convention

## Option B — custom `NodeInfo` struct ✅ (chosen)

```cpp
struct NodeInfo {
    enum Type { SOURCE, SINK, SUBMISSION, REVIEWER };
    Type type;
    int id;  // original submission/reviewer id; 0 for SOURCE/SINK
    bool operator==(const NodeInfo& o) const { return type==o.type && id==o.id; }
};
```

- Self-documenting: when walking edges after max-flow, node role is immediately readable
- No external lookup map needed
- Requires adding `operator==` (modest addition explicitly permitted by the project spec)
- Slightly more boilerplate, but zero algorithmic difference

## Decision

**Option B.** Readability of result-extraction code outweighs the minor extra boilerplate, especially for the risk analysis loop where we repeatedly inspect reviewer nodes.