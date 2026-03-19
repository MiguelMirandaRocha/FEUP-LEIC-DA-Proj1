# Design Choice: Optional Risk Output File in Batch Mode

## Context

Batch mode is invoked as:

```
./myProg -b input.csv [risk_output.csv]
```

The original implementation required exactly four CLI arguments, making `risk_output.csv` mandatory. This conflicted with the project spec, which shows the risk output path as optional (`[risk_output.csv]`).

## Decision

Make the risk output file optional. When omitted, risk analysis still runs internally but no file is written.

## Implementation

`CommandLineInterface::start` now accepts `argc == 3` (no risk file) or `argc == 4` (with risk file):

```cpp
if (argc >= 3 && argc <= 4 && std::string(argv[1]) == "-b") {
    std::string riskFile = (argc == 4) ? argv[3] : "";
    runBatchMode(argv[2], riskFile);
    return;
}
```

`runBatchMode` receives an empty string when no risk file is given. When `OutputWriter::writeRiskAnalysis` is wired up, it must check for an empty path and skip writing.

`runBatchMode` is private and only ever called from `start`, so no default parameter is needed in the header — the optional logic is fully handled in `start`.

## Trade-offs

- Keeping a single `runBatchMode(inputFile, riskFile)` signature avoids overload proliferation.
- An empty string as sentinel is simple and consistent with how `OutputWriter` will guard writes elsewhere.