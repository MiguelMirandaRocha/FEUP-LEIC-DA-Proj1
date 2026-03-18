# Design Choices

Individual design decision documents live in [`docs/`](docs/). This file is an index.

| Document | Summary |
|----------|---------|
| [graph-node-type.md](docs/graph-node-type.md) | Why `Graph<NodeInfo>` was chosen over `Graph<int>` |
| [parser-placement.md](docs/parser-placement.md) | Why CSV parsing lives in a dedicated `DataParser` class |
| [mutable-priority-queue.md](docs/mutable-priority-queue.md) | Why the `MutablePriorityQueue.h` include is removed from `Graph.h` |
| [t23-t24-scope.md](docs/t23-t24-scope.md) | T2.3 / T2.4 are outline-only, no implementation |
| [batch-optional-risk-output.md](docs/batch-optional-risk-output.md) | Risk output file is optional in batch mode |