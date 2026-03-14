# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build & Run

```bash
# Build
mkdir -p cmake-build-debug && cd cmake-build-debug
cmake .. && make

# Interactive mode
./cmake-build-debug/myProg

# Batch mode (risk output file is required)
./cmake-build-debug/myProg -b input.csv risk_output.csv
```

CMake 3.10+, C++17. Output binary: `myProg`.

//TODO: add command to regenerate Doxygen HTML

---

## Code Style

CamelCase for class names, camelCase for methods and variables
Inline comments are discouraged
Prefer Clarity over Cleverness: Avoid obscure C++ templates or one-liners.
Modularity: Favor small modular functions instead of giant ones
Comments: Explain the 'Why', not the 'What'.
Respect Existing Patterns in include/ directory
Grouping by Function: Avoid Interspersed helper functions and core logic
Minimalism: Do not add "gold plating" features. Implement exactly what the Project I Description requires.
Utilize namespace std at the top of files, dont use std::
Do NOT include spaces on code for in-line alignments (for example aligning breaks on a switch-case)

---

## File Structure

```
include/
  Graph.h                      MODIFY: remove MutablePriorityQueue include
  MutablePriorityQueue.h       Do not use — kept for reference only
  CommandLineInterface.h       MODIFY: add display methods for assignment/risk results
  DataParser.h                 IMPLEMENT: CSV tokenisation and section parsing (currently empty)
  Types.h                      NEW: shared structs Assignment, MissingReview
  NodeInfo.h                   NEW: NodeInfo struct — T in Graph<NodeInfo>
  FlowSolver.h                 NEW: builds Graph<NodeInfo>, runs Edmonds-Karp, extracts results
  OutputWriter.h               NEW: writes assignment and risk CSV output

src/
  CommandLineInterface.cpp     MODIFY: wire DataParser + FlowSolver + OutputWriter; implement stubs
  DataParser.cpp               IMPLEMENT: (currently empty)
  FlowSolver.cpp               NEW: Edmonds-Karp implementation
  OutputWriter.cpp             NEW: CSV output implementation

main.cpp                       MINOR: already handles -b dispatch via CommandLineInterface::start
CMakeLists.txt                 MODIFY: add FlowSolver.cpp, OutputWriter.cpp to add_executable
```

**Note:** `CommandLineInterface` serves as the combined UI (menu) and data orchestrator. It owns
all domain data and results, replacing the `Menu` + `ConferenceManager` split described in earlier
planning documents.

---

## Class Responsibilities & Signatures

### `Types.h`  (`include/Types.h`)
Shared result structs included by `FlowSolver`, `OutputWriter`, and `CommandLineInterface`.
No .cpp needed.
```cpp
struct Assignment {
    int submissionId;
    int reviewerId;
    int matchedDomain;  // the topic number through which the pair matched
};

struct MissingReview {
    int submissionId;
    int domain;
    int missingCount;
};
```

---

### `NodeInfo`  (`include/NodeInfo.h`)
```cpp
struct NodeInfo {
    enum Type { SOURCE, SINK, SUBMISSION, REVIEWER };
    Type type;
    int id;   // original submission/reviewer id; 0 for SOURCE and SINK
    bool operator==(const NodeInfo& o) const { return type==o.type && id==o.id; }
};
```

//TODO: document why NodeInfo was chosen over plain int — see DesignChoices.md

---

### `DataParser`  (`include/DataParser.h` / `src/DataParser.cpp`)
Static utility class. Owns no state. Currently placeholder (both files are empty).
Called once by `CommandLineInterface::loadInputFile`.
```cpp
class DataParser {
public:
    // Parses a .csv file. Returns true only if no errors.
    // @complexity O(N+M) where N=submissions, M=reviewers
    static bool parse(const std::string& filename,
                      std::vector<Submission>& submissions,
                      std::vector<Reviewer>& reviewers,
                      Parameters& params,
                      ControlSettings& control,
                      std::vector<std::string>& errors);
private:
    static std::string trim(const std::string& s);
    // Splits a CSV line AND strips any trailing # comment from each token.
    static std::vector<std::string> splitCSV(const std::string& line);

    static bool parseSubmissions(std::ifstream& file, std::vector<Submission>& out,
                                 std::vector<std::string>& errors);
    static bool parseReviewers(std::ifstream& file, std::vector<Reviewer>& out,
                               std::vector<std::string>& errors);
    static bool parseParameters(std::ifstream& file, Parameters& out,
                                std::vector<std::string>& errors);
    static bool parseControl(std::ifstream& file, ControlSettings& out,
                             std::vector<std::string>& errors);
};
```

Parsing rules:
- Lines starting with `#` are section headers or standalone comments — skip the whole line.
- `#` can also appear mid-line on data rows: everything from `#` to end-of-line is ignored.
  `splitCSV` must strip this before splitting fields.
- Quoted strings (e.g. `"The Eternal Wheel"`) are stripped of surrounding `"`.
- Missing secondary topic/expertise → field stays 0 (topics are numbered 1..K so 0 is safe sentinel).
- Duplicate IDs in same section → error added, parsing continues to collect all errors.
- Error messages go to `stderr` (batch mode) or are shown in the menu (interactive mode).

//TODO: document any CSV edge cases found during testing (Windows `\r\n` line endings, BOM, empty sections)

---

### `FlowSolver`  (`include/FlowSolver.h` / `src/FlowSolver.cpp`)
Owns `Graph<NodeInfo>` and all result data. Instantiated fresh each time `runAssignmentAlgorithm` is called.

Flow network (T2.1 — primary domains only):
```
source  →  submission_i    capacity = minReviewsPerSubmission
sub_i   →  reviewer_j      capacity = 1   (only if primaryTopic == primaryExpertise)
reviewer_j  →  sink         capacity = maxReviewsPerReviewer
```
Assignment is complete when `max_flow == Σ minReviewsPerSubmission over all submissions`.

`matchedDomain` in `Assignment` = `submission.primaryTopic` (retrieved from the submission object
during `extractResults`, not stored on the edge).

```cpp
class FlowSolver {
public:
    FlowSolver(const std::vector<Submission>& subs,
               const std::vector<Reviewer>& revs,
               const Parameters& params);

    // Builds graph and runs Edmonds-Karp (primary domains only).
    // Returns true if all submissions meet minReviewsPerSubmission.
    // @complexity O(V * E^2)
    bool solve();

    // Risk K=1: for each reviewer, zero their capacity and re-run.
    // Returns sorted list of IDs of reviewers whose absence makes assignment impossible.
    // @complexity O(R * V * E^2)
    std::vector<int> computeRiskyReviewers();

    const std::vector<Assignment>&    getAssignments()    const;
    const std::vector<MissingReview>& getMissingReviews() const;

private:
    const std::vector<Submission>& subs;
    const std::vector<Reviewer>&   revs;
    const Parameters&              params;

    Graph<NodeInfo> graph;
    NodeInfo source = {NodeInfo::SOURCE, 0};
    NodeInfo sink   = {NodeInfo::SINK,   0};

    std::vector<Assignment>    assignments;
    std::vector<MissingReview> missingReviews;

    void buildGraph();

    // BFS on residual graph. Fills parent map (vertex → incoming edge).
    // Returns true if sink is reachable.
    bool bfs(std::unordered_map<Vertex<NodeInfo>*, Edge<NodeInfo>*>& parent);

    // Runs Edmonds-Karp; returns total flow achieved.
    int edmondsKarp();

    // Populates assignments (sorted by submissionId) and missingReviews (sorted by submissionId).
    // matchedDomain is read from the Submission object, not from the edge.
    void extractResults();

    // Resets flow to 0 on ALL edges including reverse edges, for clean re-run.
    void resetFlows();

    void disableReviewer(int reviewerId);  // sets reviewer→sink edge capacity to 0
    void enableReviewer(int reviewerId);   // restores reviewer→sink edge capacity to maxReviewsPerReviewer
};
```

//TODO: document Edmonds-Karp complexity and why BFS (shortest augmenting path) is chosen over DFS

---

### `OutputWriter`  (`include/OutputWriter.h` / `src/OutputWriter.cpp`)
Static utility. Writes exactly the CSV formats from the project spec (Figures 2, 3, 4).
All output sections are sorted as required by the spec.

```cpp
class OutputWriter {
public:
    // Successful assignment (assignments non-empty):
    //   writes #SubmissionId,ReviewerId,Match  sorted by submissionId
    //   writes #ReviewerId,SubmissionId,Match  sorted by reviewerId  (dual view, re-sorted)
    //   writes #Total: N
    // Unsuccessful (missing non-empty):
    //   writes #SubmissionId,Domain,MissingReviews  sorted by submissionId
    static void writeAssignments(const std::string& filename,
                                 const std::vector<Assignment>& assignments,
                                 const std::vector<MissingReview>& missing);

    // Writes #Risk Analysis: K  then sorted list of risky reviewer IDs.
    static void writeRiskAnalysis(const std::string& filename,
                                  int K,
                                  const std::vector<int>& riskyReviewers);
};
```

//TODO: document default output filename ("output.csv") and when it is used vs. the CLI risk output path

---

### `CommandLineInterface`  (modify existing — `include/CommandLineInterface.h` / `src/CommandLineInterface.cpp`)
Single class that handles both the interactive menu and data orchestration.
Owns all domain data and results. Existing stubs must be wired to real implementations.

Current stub methods to implement:
- `loadInputFile()` — call `DataParser::parse`; display errors from result
- `dataValidator()` — validate loaded data or report not loaded
- `runAssignmentAlgorithm()` — create `FlowSolver`, call `solve()`, store results;
  call `OutputWriter` only if `GenerateAssignments != 0`
- `riskAnalysis()` — call `FlowSolver::computeRiskyReviewers()`, write via `OutputWriter`
- `exportOutputFile()` — write assignment results to a user-specified file
- `runBatchMode()` — chain load → assign → risk → write

New private display methods to add:
```cpp
void handleShowAssignmentResults() const;
void handleShowRiskResults() const;
```

New private fields to add:
```cpp
std::vector<Submission>    submissions;
std::vector<Reviewer>      reviewers;
Parameters                 params;
ControlSettings            control;
std::vector<Assignment>    lastAssignments;
std::vector<MissingReview> lastMissing;
std::vector<int>           lastRiskyReviewers;
bool assignmentDone = false;
```

`GenerateAssignments` values handled:
- `0` — run FlowSolver, store results, do NOT call OutputWriter
- `1` — primary domains only (T2.1); call OutputWriter
- `2` — primary + secondary submission domains, primary reviewer expertise only (T2.4 outline)
- `3` — out of scope per project clarification; report unsupported

**Batch mode** (`runBatchMode`): risk output file is optional.
`./myProg -b input.csv` and `./myProg -b input.csv risk_output.csv` are both valid.
When omitted, risk analysis runs internally but no file is written. See [docs/batch-optional-risk-output.md](docs/batch-optional-risk-output.md).

---

## Implementation Order

1. DONE `include/Types.h` + `include/NodeInfo.h` — write the structs
2. DONE `include/DataParser.h` + `src/DataParser.cpp` — implement (files exist, currently empty); test with Figure 1 sample from spec
3. Fazer o command line interface para explorar os dados direito; 
3. `include/Graph.h` — remove `MutablePriorityQueue` include
4. `include/FlowSolver.h` + `src/FlowSolver.cpp` — T2.1 core
   - `extractResults`: sort assignments by submissionId; sort missingReviews by submissionId
   - `matchedDomain` = look up submission.primaryTopic from the subs vector
   - `resetFlows`: zero flow on forward AND reverse edges
5. `include/OutputWriter.h` + `src/OutputWriter.cpp` — write formatted CSV; dual view re-sorted by reviewerId
6. `CMakeLists.txt` — add `FlowSolver.cpp`, `OutputWriter.cpp` to `add_executable`
7. Wire `CommandLineInterface` — implement stubs; respect `GenerateAssignments=0`; test batch end-to-end
8. `FlowSolver::computeRiskyReviewers` — T2.2; sort returned IDs
9. `CommandLineInterface` display methods — show results in interactive mode
10. Doxygen comments + complexity notes — T1.3 last, once logic is stable

---

## Implementation Scope

| Task | Status | Notes |------|--------|-------|
| T1.1 | Done | Interactive menu (`CommandLineInterface`) |
| T1.2 | Pending | `DataParser` + `CommandLineInterface::loadInputFile` |
| T1.3 | Pending | Doxygen on all implemented code |
| T2.1 | Pending | `FlowSolver::solve()` — primary domains only |
| T2.2 | Pending | `FlowSolver::computeRiskyReviewers()` — risk K=1 only (K>1 out of scope) |
| T2.3 | Outline only | Approach + complexity discussion, no code |
| T2.4 | Outline only | Approach + complexity discussion, no code (GenerateAssignments=3 out of scope) |

//TODO: update status column as tasks are completed

---

## Verification

- Build: `cd cmake-build-debug && cmake .. && make`
- Batch smoke test with Figure 1 sample: `./myProg -b sample.csv risk.csv`
  → assignment output must match Figure 2 format (sorted, correct `#Total: N`)
- Interactive: Load file → Explore Data → Run Assignment → show results
- Risk test: craft a dataset where one reviewer is the sole expert for a topic
  → that reviewer must appear in the risk output
- `GenerateAssignments=0` test: run with value 0, confirm no output file is created but assignment still runs internally

//TODO: document sample .csv test files added to the repo and their expected outputs