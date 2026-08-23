# Scientific Conference Organization Tool

<p align="center">
  <img src="max-flow.png" width="400"/>
</p>

![Project Grade](https://img.shields.io/badge/Project_Grade-19.1%2F20-1E90FF?style=for-the-badge&labelColor=21262d)
![Course](https://img.shields.io/badge/Course-DA-1E90FF?style=for-the-badge&labelColor=21262d)
![Course Grade](https://img.shields.io/badge/Course_Grade-17%2F20-1E90FF?style=for-the-badge&labelColor=21262d)
![Year](https://img.shields.io/badge/Year-2025%2F26-1E90FF?style=for-the-badge&labelColor=21262d)

## Project Description

A tool designed in C++ that automates reviewer assignment for scientific conference submissions using maximum flow (Edmonds-Karp algorithm). Given a set of paper submissions and available reviewers, each with topic domains/expertise, the tool builds a flow network and computes an optimal assignment that respect workload requirements and min reviews per paper.  The project guidelines are located on [`ProjectDescription.pdf`](./ProjectDescription.pdf).

This project was developed by myself (up202405484@up.pt) and Eduarda Magno (up202305236@up.pt) for the Design de Algoritmos (DA) course unit, FEUP, 2025/26.

> This repository is a personal mirror (with full commit history preserved) of the original group submission on the FEUP Repo.

## My Contribution

Since this project was done by a small group, we both had impact in most areas. However, I had impact on the following: 
- `DataParser` (loading submissions/reviewers/topics from CSV datasets);
- `OutputWriter` (writing assignments and risk analysis results);
- `CommandLineInterface` and its interactive/batch flags; 
- risk analysis feature on top of the base assignment;
- Testing with the provided datasets;
- Doxygen Documentation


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

This command generates and updates all documentation to `docs/html/index.html`:

```bash
doxygen Doxyfile
```
