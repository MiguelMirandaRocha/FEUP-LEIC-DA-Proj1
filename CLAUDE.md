# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build & Run

```bash
# Build
mkdir -p cmake-build-debug && cd cmake-build-debug
cmake .. && make

# Interactive mode
./cmake-build-debug/myProg

# Batch mode — output.csv receives ALL output (assignments + risk analysis)
./cmake-build-debug/myProg -b input.csv output.csv
```

CMake 3.10+, C++17. Output binary: `myProg`.

```bash
# Generate Doxygen HTML (run from project root, requires a Doxyfile)
doxygen Doxyfile
# Output goes to docs/html/index.html
```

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

## Doxygen Guidelines

All public API goes in **header files** (`.h`), not `.cpp`. That is where callers look.

### Required tags for every public function

```cpp
/**
 * @brief  One sentence — what this function achieves (not how).
 *
 * Longer explanation only when the "why" is non-obvious.
 *
 * @param  paramName  What it represents and any constraints (e.g. "must be > 0").
 * @return What is returned, including the meaning of edge cases (e.g. false on error).
 * @throws std::runtime_error  When and why this is thrown.
 * @note   Caller constraints or side effects worth highlighting.
 * @complexity O(...)  Always include for non-trivial algorithms.
 */
```

### Rules

- **`@brief` answers "what", the body answers "why"** — never restate the function name.
  Bad: `@brief Gets the name.`  Good: `@brief Returns the reviewer's display name as stored in the input CSV.`
- **One `@param` line per parameter** — include the name and its role/constraints.
- **`@return` covers error values too** — e.g. `@return true if all submissions are fully covered; false if any shortfall exists`.
- **`@complexity`** is mandatory on `solve()`, `edmondsKarp()`, `bfs()`, `computeRiskyReviewers()`, `parse()`.
- **Private helpers** only need a `@brief` and `@complexity` if non-trivial; skip `@param`/`@return` for obvious ones.
- **Structs and enums**: add a `///` line comment on each field explaining its invariant (e.g. `0` sentinel meaning).

### Grouping with @defgroup / @ingroup

Use module groups so the HTML output is organised by concern, not just by file:

```cpp
// In Types.h — define the group once:
/** @defgroup DataModel Data Model
 *  Shared structs used across DataParser, ReviewerAssignmentSolver, and OutputWriter.
 */

// In every file that belongs to the group:
/** @ingroup DataModel */
struct Assignment { ... };
```

Suggested groups: `DataModel`, `Parsing`, `FlowAlgorithm`, `Output`, `CLI`.

### Doxyfile key settings

| Setting | Value |
|---------|-------|
| `PROJECT_NAME` | `"Scientific Conference Organization Tool"` |
| `INPUT` | `include/ src/` |
| `RECURSIVE` | `NO` |
| `EXTRACT_ALL` | `YES` |
| `GENERATE_LATEX` | `NO` |
| `OUTPUT_DIRECTORY` | `docs/` |

---

## File Structure

```
include/
  Graph.h                      Do not modify
  MutablePriorityQueue.h       Do not use — kept for reference only
  CommandLineInterface.h       MODIFY: add display methods for assignment/risk results
  DataParser.h                 DONE: CSV tokenisation and section parsing
  Types.h                      NEW: shared structs Assignment, MissingReview
  NodeInfo.h                   NEW: NodeInfo struct — T in Graph<NodeInfo>
  ReviewerAssignmentSolver.h                 NEW: builds Graph<NodeInfo>, runs Edmonds-Karp, extracts results
  OutputWriter.h               NEW: writes assignment and risk CSV output

src/
  CommandLineInterface.cpp     MODIFY: wire DataParser + ReviewerAssignmentSolver + OutputWriter; implement stubs
  DataParser.cpp               DONE
  ReviewerAssignmentSolver.cpp               NEW: Edmonds-Karp implementation
  OutputWriter.cpp             NEW: CSV output implementation

main.cpp                       MINOR: already handles -b dispatch via CommandLineInterface::start
CMakeLists.txt                 MODIFY: add ReviewerAssignmentSolver.cpp, OutputWriter.cpp to add_executable
```

**Note:** `CommandLineInterface` serves as the combined UI (menu) and data orchestrator. It owns
all domain data and results, replacing the `Menu` + `ConferenceManager` split described in earlier
planning documents.

---

## Class Responsibilities & Signatures

### `Types.h`  (`include/Types.h`)
Shared result structs included by `ReviewerAssignmentSolver`, `OutputWriter`, and `CommandLineInterface`.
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
Static utility class. Owns no state. Implementation complete.
Called once by `CommandLineInterface::loadInputFile`.
```cpp
class DataParser {
public:
    /**
     * @brief Parses a conference CSV file into domain objects.
     *
     * Sections must appear in order: Submissions, Reviewers, Parameters, Control.
     * Lines beginning with '#' are headers/comments and are skipped entirely.
     * Inline '#' comments are stripped from data rows before field splitting.
     *
     * @param filename     Path to the input CSV file.
     * @param submissions  Populated with parsed Submission objects (cleared first).
     * @param reviewers    Populated with parsed Reviewer objects (cleared first).
     * @param params       Populated with algorithm parameters.
     * @param control      Populated with control settings (GenerateAssignments, etc.).
     * @param errors       One entry appended per error found; parsing continues to collect all.
     * @return true if no errors were encountered; false if errors is non-empty.
     * @note Duplicate IDs within a section are treated as errors but do not stop parsing.
     * @complexity O(N + M) where N = number of submissions, M = number of reviewers.
     */
    static bool parse(const std::string& filename,
                      std::vector<Submission>& submissions,
                      std::vector<Reviewer>& reviewers,
                      Parameters& params,
                      ControlSettings& control,
                      std::vector<std::string>& errors);
private:
    /// @brief Strips leading and trailing whitespace from s.
    static std::string trim(const std::string& s);

    /**
     * @brief Splits a CSV line into tokens and strips any trailing '#...' comment.
     * @return Vector of trimmed, unquoted field strings.
     */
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

### `ReviewerAssignmentSolver`  (`include/ReviewerAssignmentSolver.h` / `src/ReviewerAssignmentSolver.cpp`)
Owns `Graph<NodeInfo>` and all result data. Instantiated fresh each time `runAssignmentAlgorithm` is called.

Flow network (T2.1 — primary domains only, GenerateAssignments=1):
```
source  →  submission_i    capacity = minReviewsPerSubmission
sub_i   →  reviewer_j      capacity = 1   (only if submission.primaryTopic == reviewer.primaryExpertise)
reviewer_j  →  sink         capacity = maxReviewsPerReviewer
```

Flow network extension (GenerateAssignments=2 — primary + secondary submission domains):
```
source  →  submission_i    capacity = minReviewsPerSubmission
sub_i   →  reviewer_j      capacity = 1   (if primaryTopic==primaryExpertise OR secondaryTopic==primaryExpertise)
reviewer_j  →  sink         capacity = maxReviewsPerReviewer
```
Only reviewer primary expertise is used for matching (SecondaryReviewerExpertise is not used even in T2.4).

Assignment is complete when `max_flow == Σ minReviewsPerSubmission over all submissions`.

`matchedDomain` in `Assignment` = whichever submission domain was used to create the edge:
- T2.1: always `submission.primaryTopic`
- T2.4: `submission.primaryTopic` if that matched, else `submission.secondaryTopic`
The domain must be stored on the edge at graph-build time (not derivable later from the assignment alone).

```cpp
class ReviewerAssignmentSolver {
public:
    /**
     * @brief Constructs a solver for the given conference data.
     * @param subs    Submissions to be reviewed.
     * @param revs    Available reviewers.
     * @param params  Capacity parameters (min reviews per submission, max per reviewer).
     */
    ReviewerAssignmentSolver(const std::vector<Submission>& subs,
               const std::vector<Reviewer>& revs,
               const Parameters& params);

    /**
     * @brief Builds the flow network and runs Edmonds-Karp to assign reviewers.
     *
     * Which domains are used depends on params.generateAssignments (1 = primary only,
     * 2 = primary + secondary submission domains). Results are stored internally and
     * accessible via getAssignments() and getMissingReviews().
     *
     * @return true if every submission reached minReviewsPerSubmission; false if any shortfall.
     * @complexity O(V * E^2) where V = N + M + 2, E ≤ N + M + N*M.
     */
    bool solve();

    /**
     * @brief Identifies reviewers whose individual absence makes full assignment impossible (K=1).
     *
     * For each reviewer, disables their sink edge, resets flow, re-runs Edmonds-Karp,
     * then restores them. A reviewer is risky if the re-run flow falls below the required total.
     * solve() must be called before this method.
     *
     * @return Sorted vector of risky reviewer IDs (empty if none are risky).
     * @complexity O(M * V * E^2) where M = number of reviewers.
     */
    std::vector<int> computeRiskyReviewers();

    /// @brief Returns assignments produced by the last solve() call, sorted by submissionId.
    const std::vector<Assignment>&    getAssignments()    const;

    /// @brief Returns per-submission shortfalls from the last solve() call, sorted by submissionId.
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

    /**
     * @brief Constructs the three-layer flow network (source → submissions → reviewers → sink).
     * @note matchedDomain is stored on each sub→reviewer edge at build time.
     */
    void buildGraph();

    /**
     * @brief BFS on the residual graph to find a shortest augmenting path.
     *
     * Uses BFS (not DFS) to guarantee the Edmonds-Karp O(V*E^2) bound.
     *
     * @param parent  Filled with the incoming edge for each visited vertex.
     * @return true if the sink is reachable from the source.
     * @complexity O(V + E).
     */
    bool bfs(std::unordered_map<Vertex<NodeInfo>*, Edge<NodeInfo>*>& parent);

    /**
     * @brief Runs Edmonds-Karp (BFS-augmented Ford-Fulkerson) to completion.
     * @return Total flow achieved.
     * @complexity O(V * E^2).
     */
    int edmondsKarp();

    /**
     * @brief Populates assignments and missingReviews from the current flow state.
     *
     * Reads matchedDomain from each saturated sub→reviewer edge (stored at build time).
     * Both vectors are sorted by submissionId on exit.
     */
    void extractResults();

    /**
     * @brief Resets flow to 0 on every edge including reverse edges.
     * @note Must be called before re-running edmondsKarp() for risk analysis.
     */
    void resetFlows();

    /// @brief Sets the reviewer→sink edge capacity to 0, effectively removing the reviewer.
    void disableReviewer(int reviewerId);

    /// @brief Restores the reviewer→sink edge capacity to params.maxReviewsPerReviewer.
    void enableReviewer(int reviewerId);
};
```

---

### `OutputWriter`  (`include/OutputWriter.h` / `src/OutputWriter.cpp`)
Static utility. Writes exactly the CSV formats from the project spec (Figures 2, 3, 4).
All output sections are sorted as required by the spec.

```cpp
class OutputWriter {
public:
    /**
     * @brief Writes reviewer assignment results to a CSV file.
     *
     * Always writes the submission-sorted view, the reviewer-sorted dual view,
     * and the #Total line. If `missing` is non-empty, also appends the missing-reviews
     * section — both sections coexist in the same file for partial assignments.
     *
     * @param filename     Path to the output file (created or overwritten).
     * @param assignments  Successful assignments, pre-sorted by submissionId.
     * @param missing      Submissions that fell short of minReviewsPerSubmission; empty on full success.
     * @throws std::runtime_error if the file cannot be opened.
     */
    static void writeAssignments(const std::string& filename,
                                 const std::vector<Assignment>& assignments,
                                 const std::vector<MissingReview>& missing);

    /**
     * @brief Appends the risk analysis section to an existing output file.
     *
     * Appends (does not overwrite) so it can follow the assignment section written
     * by writeAssignments(). The order of sections is immaterial per spec.
     *
     * @param filename        Path to the file to append to.
     * @param K               The RiskAnalysis parameter value used (written as "#Risk Analysis: K").
     * @param riskyReviewers  Sorted reviewer IDs whose absence breaks assignment; empty = no risk.
     * @throws std::runtime_error if the file cannot be opened.
     */
    static void writeRiskAnalysis(const std::string& filename,
                                  int K,
                                  const std::vector<int>& riskyReviewers);
};
```

**Exact output format (confirmed from SimpleDatasets):**
- Field separator: `, ` (comma + space) in data rows.
- `#Total: N` — N is the total number of successful assignment pairs.
- Partial assignment: both the assignment section AND the missing section appear in the same file (see dataset1, dataset6).
- Risk section is appended to the same `OutputFileName` output file (see dataset3, dataset5, dataset9).
- When no reviewers are risky: `#Risk Analysis: 1` header followed by a blank line (see dataset3, dataset11).
- When reviewers are risky: IDs listed on one line, comma+space separated (e.g. `7, 8`).
- The optional `risk_output.csv` argument in batch mode is a separate additional file for the risk section only.

---

### `CommandLineInterface`  (modify existing — `include/CommandLineInterface.h` / `src/CommandLineInterface.cpp`)
Single class that handles both the interactive menu and data orchestration.
Owns all domain data and results. Existing stubs must be wired to real implementations.

Current stub methods to implement:
- `loadInputFile()` — call `DataParser::parse`; display errors from result
- `dataValidator()` — validate loaded data or report not loaded
- `runAssignmentAlgorithm()` — create `ReviewerAssignmentSolver`, call `solve()`, store results;
  call `OutputWriter` only if `GenerateAssignments != 0`
- `riskAnalysis()` — call `ReviewerAssignmentSolver::computeRiskyReviewers()`, write via `OutputWriter`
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

`GenerateAssignments` values handled (value 3 is out of scope — corresponds to T2.4 which is outline-only):
- `0` — run ReviewerAssignmentSolver, store results, do NOT call OutputWriter
- `1` — primary submission domain only (T2.1); call OutputWriter
- `2` — primary + secondary submission domains, primary reviewer expertise only; call OutputWriter

**Batch mode** (`runBatchMode`): `./myProg -b input.csv output.csv`
The CLI argument `output.csv` overrides `OutputFileName` from the CSV. All output — assignments and risk analysis — goes to that single file. If the CLI argument is omitted, fall back to `OutputFileName` (default: `"output.csv"`).

---

## Implementation Order

1. DONE `include/Types.h` + `include/NodeInfo.h` — write the structs
2. DONE `include/DataParser.h` + `src/DataParser.cpp` — implement CSV parsing; test with SimpleDatasets/input/dataset1.csv
3. DONE `include/Graph.h` — no changes needed (MutablePriorityQueue kept)
4. `include/ReviewerAssignmentSolver.h` + `src/ReviewerAssignmentSolver.cpp` — T2.1 core (GenerateAssignments=1)
   - `extractResults`: sort assignments by submissionId; sort missingReviews by submissionId
   - `matchedDomain` = store domain on edge at build time (primaryTopic); retrieve during extractResults
   - `resetFlows`: zero flow on forward AND reverse edges
   - Verify against SimpleDatasets/input/dataset2–9 and expected outputs
5. DONE `include/OutputWriter.h` + `src/OutputWriter.cpp` — write formatted CSV; dual view re-sorted by reviewerId
6. `CMakeLists.txt` — add `ReviewerAssignmentSolver.cpp`, `OutputWriter.cpp` to `add_executable`
7. Wire `CommandLineInterface` — implement stubs; respect `GenerateAssignments=0`; test batch end-to-end
8. `ReviewerAssignmentSolver::computeRiskyReviewers` — T2.2; sort returned IDs; verify with dataset5, dataset9
9. Extend `ReviewerAssignmentSolver::buildGraph` for GenerateAssignments=2 — add secondary submission domain edges; matchedDomain = domain used for the edge; verify with dataset10–14
10. `CommandLineInterface` display methods — show results in interactive mode
11. Doxygen comments + complexity notes — T1.3 last, once logic is stable

---

## Implementation Scope

| Task | Status | Notes |
|------|--------|-------|
| T1.1 | Done | Interactive menu (`CommandLineInterface`) |
| T1.2 | Done | `DataParser` + `CommandLineInterface::loadInputFile` |
| T1.3 | Pending | Doxygen on all implemented code |
| T2.1 | Pending | `ReviewerAssignmentSolver::solve()` + GenerateAssignments=2 extension — primary and secondary domains |
| T2.2 | Pending | `ReviewerAssignmentSolver::computeRiskyReviewers()` — risk K=1 only (K>1 out of scope) |
| T2.3 | Outline only | Approach + complexity discussion, no code |
| T2.4 | Outline only | GenerateAssignments=3: primary+secondary submission domains AND primary+secondary reviewer expertise — outline approach only, no code |

---

## SimpleDatasets

Reference inputs and expected outputs are in `SimpleDatasets/input/` and `SimpleDatasets/output/`.
See `SimpleDatasets/README.md` for a full scenario description of each dataset.

| Datasets | Scenario |
|----------|----------|
| 1 | Spec Figure 1 example — partial assignment (some reviews missing) |
| 2–4 | Primary domains only (GenerateAssignments=1) — various coverage levels |
| 3, 5, 9 | Risk analysis enabled — no risky / all risky / only reviewers 7 & 8 risky |
| 6–7 | Partial assignment — one or multiple submissions undercovered |
| 8 | Full coverage, exact capacity fit |
| 10–12 | Secondary submission domain enabled (GenerateAssignments=2) |
| 11, 13, 14 | Secondary domain + risk analysis |

**Output format rules confirmed from datasets:**
- Field separator in data rows: `, ` (comma + space).
- Partial assignment: both the `#SubmissionId,ReviewerId,Match` section AND the `#SubmissionId,Domain,MissingReviews` section appear in the same output file (datasets 1, 6, 14).
- `#Total: N` counts only the successfully assigned pairs, even when partial.
- Risk section goes to the same output file as the assignment section (datasets 3, 5, 9). The order of sections within the file is immaterial (per spec).
- `#Risk Analysis: M` header (M = the RiskAnalysis parameter value), then risky IDs comma+space separated on the next line, or a blank line if none are risky.
- `matchedDomain` = the submission domain used for the edge: primaryTopic for GenerateAssignments=1; whichever domain (primary or secondary) matched for GenerateAssignments=2.

---

## Verification

- Build: `cd cmake-build-debug && cmake .. && make`
- Smoke test (spec example): `./cmake-build-debug/myProg -b SimpleDatasets/input/dataset1.csv out.csv`
  → output must match `SimpleDatasets/output/dataset1.csv`
- Full coverage test: `./cmake-build-debug/myProg -b SimpleDatasets/input/dataset2.csv out.csv`
  → output must match `SimpleDatasets/output/dataset2.csv` (no missing section)
- Risk test: `./cmake-build-debug/myProg -b SimpleDatasets/input/dataset5.csv out.csv`
  → all reviewers risky; output matches `SimpleDatasets/output/dataset5.csv`
- Secondary domain test: `./cmake-build-debug/myProg -b SimpleDatasets/input/dataset10.csv out.csv`
  → all matches via domain 2; output matches `SimpleDatasets/output/dataset10.csv`
- `GenerateAssignments=0` test: edit a dataset to set value 0; confirm no output file is created but assignment still runs internally