#ifndef COMMAND_LINE_INTERFACE_H
#define COMMAND_LINE_INTERFACE_H

#include <string>
#include <vector>
#include "Types.h"

using namespace std;

/**
 * @defgroup CLI Command Line Interface
 * @brief Interactive menu and batch-mode orchestrator.
 */

/**
 * @ingroup CLI
 * @brief Handles both the interactive menu and batch-mode execution.
 *
 * Owns all domain data (submissions, reviewers, parameters) and algorithm results.
 * Acts as the single orchestrator: it calls DataParser, ReviewerAssignmentSolver, and OutputWriter
 * in the correct sequence and presents results to the user.
 */
class CommandLineInterface {
public:
    /**
     * @brief Entry point called from main(). Dispatches to batch or interactive mode.
     *
     * If `-b inputFile [outputFile]` arguments are present, runs batch mode and exits.
     * Otherwise launches the interactive menu loop via run().
     *
     * @param argc  Argument count from main().
     * @param argv  Argument vector from main().
     */
    void start(int argc, char* argv[]);

    /**
     * @brief Runs the interactive menu loop until the user chooses to exit.
     */
    void run();

private:
    // --- Owned data ---
    vector<Submission> submissions;
    vector<Reviewer>   reviewers;
    Parameters         params;
    ControlSettings    control;
    bool               dataLoaded = false; ///< Guards menu actions that require loaded data.
    
    vector<Assignment>    lastAssignments;
    vector<MissingReview> lastMissingReviews;
    vector<int>           lastRiskyReviewers;
    bool assignmentRun   = false;
    bool riskAnalysisRun = false;
    // --- Batch / startup ---

    /**
     * @brief Executes the full pipeline: load → assign → risk → write, non-interactively.
     *
     * @param inputFile   Path to the CSV input file.
     * @param outputFile  Path to the output file; overrides OutputFileName from the CSV.
     */
    void runBatchMode(const string& inputFile, const string& outputFile);

    /// @brief Prints usage instructions to stderr.
    void printUsage() const;

    // --- Menu helpers ---
    /// @brief Prints the main menu options to stdout.
    void showMenu() const;

    /// @brief Reads and validates a menu option from stdin.
    /// @return The selected option number.
    int  getOption() const;

    /// @brief Blocks until the user presses Enter (used to pause before redrawing the menu).
    void waitForEnter() const;

    // --- Menu actions ---

    /**
     * @brief Prompts for a filename, calls DataParser::parse, and reports any errors.
     * @note Sets dataLoaded = true on success.
     */
    void loadInputFile();

    /// @brief Launches the explore-data submenu.
    void handleExploreData();

    /**
     * @brief Creates a ReviewerAssignmentSolver, runs solve(), stores results, and writes output if required.
     *
     * Respects GenerateAssignments: value 0 runs the solver but skips OutputWriter.
     * @note dataLoaded must be true before calling.
     */
    void runAssignmentAlgorithm();

    /**
     * @brief Calls ReviewerAssignmentSolver::computeRiskyReviewers() and appends results via OutputWriter.
     * @note The assignment algorithm must have been run first.
     */
    void riskAnalysis();

    /**
     * @brief Prompts for a filename and writes the last assignment results to it.
     * @note The assignment algorithm must have been run first.
     */
    void exportOutputFile();

    // --- Explore data submenu ---
    /// @brief Prints the explore-data submenu options.
    void showExploreMenu() const;
    /// @brief Displays all loaded submissions with their topics.
    void handleShowSubmissions() const;
    /// @brief Displays all loaded reviewers with their expertise domains.
    void handleShowReviewers() const;
    /// @brief Displays the current Parameters and ControlSettings values.
    void handleShowParameters() const;
    /// @brief Displays submissions, reviewers, and parameters together.
    void handleShowAllData() const;
};

#endif