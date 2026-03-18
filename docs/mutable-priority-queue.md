# Design Choice: Remove `MutablePriorityQueue.h` Include

## Question

`Graph.h` includes `MutablePriorityQueue.h`, but the file is not needed for this project.

## Decision

**Remove the include.** Edmonds-Karp (BFS-based max-flow) does not use a priority queue. The include is a leftover from the course template for Prim/Dijkstra variants.