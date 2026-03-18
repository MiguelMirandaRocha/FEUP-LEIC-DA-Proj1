# Design Choice: Parser Placement

## Question

Should CSV parsing live in a dedicated `DataParser` class or inline in `CommandLineInterface::loadInputFile`?

## Decision

**Separate `DataParser` class.** Keeps I/O concerns separated from UI/orchestration logic. Easier to test and reason about independently.