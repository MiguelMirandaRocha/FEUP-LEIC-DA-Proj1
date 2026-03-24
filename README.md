# Scientific Conference Organization Tool

A C++ tool that automates reviewer assignment for scientific conference submissions using maximum flow (Edmonds-Karp algorithm).

## Overview

Given a set of paper submissions and available reviewers, each with topic domains/expertise, the tool builds a flow network and computes an optimal assignment that respects minimum reviews per submission and maximum workload per reviewer.

## Build

To compile the project:

```bash
mkdir -p cmake-build-debug && cd cmake-build-debug
cmake .. && make
```

## Usage

**Interactive mode:**
```bash
./cmake-build-debug/myProg
```

**Batch mode:**
```bash
./cmake-build-debug/myProg -b input.csv output.csv
```

## Documentation

This command generates and update all documentation to docs/html/index.html:

```bash
doxygen Doxyfile
```

## Group

Class 13, Group XX
Eduarda Magno - up202305236@up.pt
Miguel Rocha - up202405484@up.pt
