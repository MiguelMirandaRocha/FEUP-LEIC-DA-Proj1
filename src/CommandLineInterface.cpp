#include "CommandLineInterface.h"
#include "DataParser.h"
#include "ReviewerAssignmentSolver.h"
#include "OutputWriter.h"

#include <iostream>
#include <limits>

using namespace std;

/**
 * @brief Starts the program in either interactive or batch mode.
 *
 * If the program is run without arguments, it opens the normal menu.
 * If it is run with "-b input.csv output.csv", it runs in batch mode.
 *
 * @param argc Number of command line arguments.
 * @param argv Array of command line arguments.
 */
void CommandLineInterface::start(int argc, char* argv[]) {
    if (argc == 1) {
        run();
        return;
    }

    if (argc == 4 && string(argv[1]) == "-b") {
        runBatchMode(argv[2], argv[3]);
        return;
    }

    printUsage();
}

/**
 * @brief Runs the program in batch mode.
 *
 * This mode:
 * - loads the input file
 * - runs the assignment algorithm
 * - writes the output directly to the chosen file
 *
 * It is useful for testing without using the interactive menu.
 *
 * @param inputFile Path to the input CSV file.
 * @param outputFile Path to the output CSV file.
 */
void CommandLineInterface::runBatchMode(const string& inputFile, const string& outputFile) {
    submissions.clear();
    reviewers.clear();
    lastAssignments.clear();
    lastMissingReviews.clear();
    lastRiskyReviewers.clear();
    assignmentRun = false;
    riskAnalysisRun = false;
    dataLoaded = false;

    vector<string> errors;
    bool ok = DataParser::parse(inputFile, submissions, reviewers, params, control, errors);

    for (const string& err : errors)
        cerr << "[error] " << err << "\n";

    if (!ok) {
        cerr << "Failed to load input file: " << inputFile << "\n";
        return;
    }

    dataLoaded = true;

    ReviewerAssignmentSolver solver(submissions, reviewers, params, control);
    bool feasible = solver.solve();

    lastAssignments = solver.getAssignments();
    lastMissingReviews = solver.getMissingReviews();
    assignmentRun = true;

    if (!feasible)
        cerr << "[warning] Full assignment not possible. Some submissions lack enough qualified reviewers.\n";

    try {
        OutputWriter::writeAssignments(outputFile, lastAssignments, lastMissingReviews);
    } catch (const exception& e) {
        cerr << e.what() << "\n";
    }

    if (control.riskAnalysis != 0) {
        ReviewerAssignmentSolver riskSolver(submissions, reviewers, params, control);
        riskSolver.solve();
        lastRiskyReviewers = riskSolver.computeRiskyReviewers();
        riskAnalysisRun = true;

        try {
            OutputWriter::writeRiskAnalysis(outputFile, control.riskAnalysis, lastRiskyReviewers);
        } catch (const exception& e) {
            cerr << e.what() << "\n";
        }
    }

    cout << "Batch mode completed. Output written to " << outputFile << "\n";
}

/**
 * @brief Prints the correct usage of the program.
 *
 * This is shown when the command line arguments are invalid.
 */
void CommandLineInterface::printUsage() const {
    cerr << "Invalid arguments.\n";
    cerr << "Usage:\n";
    cerr << "  Interactive: ./myProg\n";
    cerr << "  Batch:       ./myProg -b input.csv output.csv\n";
}

/**
 * @brief Runs the interactive menu loop.
 *
 * The menu keeps showing until the user chooses to exit.
 */
void CommandLineInterface::run() {
    int option = -1;

    do {
        showMenu();
        option = getOption();

        switch (option) {
            case 1: loadInputFile(); break;
            case 2: handleExploreData(); break;
            case 3: runAssignmentAlgorithm(); break;
            case 4: riskAnalysis(); break;
            case 5: exportOutputFile(); break;
            case 0: cout << "Exiting program\n"; break;
            default: cout << "Invalid option.\n";
        }

        cout << endl;

    } while (option != 0);
}

/**
 * @brief Prints the main menu.
 */
void CommandLineInterface::showMenu() const {
    cout << "========================================\n";
    cout << "   Scientific Conference Assignment Tool\n";
    cout << "========================================\n";
    cout << "1. Load input CSV file\n";
    cout << "2. Explore data\n";
    cout << "3. Generate assignments\n";
    cout << "4. Run risk analysis\n";
    cout << "5. Export output\n";
    cout << "0. Exit\n";
    cout << "Option: ";
}

/**
 * @brief Waits for the user to press Enter.
 *
 * This is used to pause between menu screens.
 */
void CommandLineInterface::waitForEnter() const {
    cout << "\nPress ENTER to continue...";
    cin.get();
}

/**
 * @brief Reads one option from the menu.
 *
 * If the input is invalid, it clears the stream and returns -1.
 *
 * @return The chosen option, or -1 if the input was invalid.
 */
int CommandLineInterface::getOption() const {
    int option;

    if (!(cin >> option)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return option;
}

/**
 * @brief Loads an input CSV file chosen by the user.
 *
 * It resets previously loaded data, parses the file,
 * and stores the parsed submissions, reviewers and parameters.
 */
void CommandLineInterface::loadInputFile() {
    cout << "Enter input CSV file: ";
    string filename;
    getline(cin, filename);

    if (filename.empty()) {
        cerr << "Error: filename cannot be empty.\n";
        return;
    }

    submissions.clear();
    reviewers.clear();
    lastAssignments.clear();
    lastMissingReviews.clear();
    lastRiskyReviewers.clear();
    assignmentRun = false;
    riskAnalysisRun = false;
    dataLoaded = false;

    vector<string> errors;
    bool ok = DataParser::parse(filename, submissions, reviewers, params, control, errors);

    for (const string& err : errors)
        cerr << "  [error] " << err << "\n";

    if (!ok) {
        cerr << "Failed to load: " << filename << "\n";
        submissions.clear();
        reviewers.clear();
        return;
    }

    dataLoaded = true;
    cout << "Loaded: " << submissions.size() << " submission(s), "
         << reviewers.size() << " reviewer(s)\n";
}

/**
 * @brief Prints the submenu used to explore loaded data.
 */
void CommandLineInterface::showExploreMenu() const {
    cout << "--- Explore Data ---\n";
    cout << "1. View Submissions\n";
    cout << "2. View Reviewers\n";
    cout << "3. View Parameters & Control Settings\n";
    cout << "4. Print all data\n";
    cout << "0. Back\n";
    cout << "Option: ";
}

/**
 * @brief Handles the explore-data submenu.
 *
 * Lets the user inspect submissions, reviewers and parameters
 * after a file has been loaded.
 */
void CommandLineInterface::handleExploreData() {
    if (!dataLoaded) {
        cout << "No data loaded. Use option 1 first.\n";
        return;
    }

    int option = -1;
    do {
        showExploreMenu();
        option = getOption();

        switch (option) {
            case 1: handleShowSubmissions(); waitForEnter(); break;
            case 2: handleShowReviewers();   waitForEnter(); break;
            case 3: handleShowParameters();  waitForEnter(); break;
            case 4: handleShowAllData();     waitForEnter(); break;
            case 0: break;
            default: cout << "Invalid option.\n";
        }

    } while (option != 0);
}

/**
 * @brief Prints the loaded submissions.
 */
void CommandLineInterface::handleShowSubmissions() const {
    cout << "--- Submissions (" << submissions.size() << ") ---\n";
    for (const Submission& s : submissions) {
        cout << "  [" << s.id << "] \"" << s.title << "\""
             << "  primary=" << s.primaryTopic;
        if (s.secondaryTopic != 0)
            cout << "  secondary=" << s.secondaryTopic;
        cout << "\n";
    }
}

/**
 * @brief Prints the loaded reviewers.
 */
void CommandLineInterface::handleShowReviewers() const {
    cout << "--- Reviewers (" << reviewers.size() << ") ---\n";
    for (const Reviewer& r : reviewers) {
        cout << "  [" << r.id << "] " << r.name
             << "  primary=" << r.primaryExpertise;
        if (r.secondaryExpertise != 0)
            cout << "  secondary=" << r.secondaryExpertise;
        cout << "\n";
    }
}

/**
 * @brief Prints the current parameters and control settings.
 */
void CommandLineInterface::handleShowParameters() const {
    cout << "--- Parameters ---\n";
    cout << "  MinReviewsPerSubmission: " << params.minReviewsPerSubmission << "\n";
    cout << "  MaxReviewsPerReviewer: " << params.maxReviewsPerReviewer << "\n";
    cout << "  PrimaryReviewerExpertise: " << params.primaryReviewerExpertise << "\n";
    cout << "  SecondaryReviewerExpertise: " << params.secondaryReviewerExpertise << "\n";
    cout << "  PrimarySubmissionDomain: " << params.primarySubmissionDomain << "\n";
    cout << "  SecondarySubmissionDomain: " << params.secondarySubmissionDomain << "\n";
    cout << "--- Control ---\n";
    cout << "  GenerateAssignments: " << control.generateAssignments << "\n";
    cout << "  RiskAnalysis: " << control.riskAnalysis << "\n";
    cout << "  OutputFileName: " << control.outputFileName << "\n";
}

/**
 * @brief Prints all currently loaded data.
 *
 * This includes submissions, reviewers and parameters.
 */
void CommandLineInterface::handleShowAllData() const {
    handleShowSubmissions();
    handleShowReviewers();
    handleShowParameters();
}

/**
 * @brief Runs the reviewer assignment algorithm.
 *
 * This creates a solver, computes the assignments,
 * stores the results, and optionally writes them to a file.
 */
void CommandLineInterface::runAssignmentAlgorithm() {
    if (!dataLoaded) {
        cout << "No data loaded. Use option 1 first.\n";
        return;
    }

    ReviewerAssignmentSolver solver(submissions, reviewers, params, control);
    bool feasible = solver.solve();

    lastAssignments = solver.getAssignments();
    lastMissingReviews = solver.getMissingReviews();
    assignmentRun = true;

    cout << "Assignment algorithm executed.\n";
    cout << "Assignments found: " << lastAssignments.size() << "\n";

    if (feasible) {
        cout << "A full assignment is possible.\n";
    } else {
        cout << "A full assignment is NOT possible.\n";
        cout << "Missing review entries: " << lastMissingReviews.size() << "\n";
    }

    if (control.generateAssignments != 0) {
        try {
            OutputWriter::writeAssignments(control.outputFileName,
                                           lastAssignments,
                                           lastMissingReviews);
            cout << "Output written to " << control.outputFileName << "\n";
        } catch (const exception& e) {
            cerr << e.what() << "\n";
        }
    }
}

/**
 * @brief Runs Risk Analysis (K=1): identifies which single reviewer's absence
 *        would make a full assignment impossible.
 *
 * For each reviewer, the solver temporarily disables that reviewer, resets
 * and re-runs Edmonds-Karp, then checks whether the required flow is still
 * achievable. Reviewers for which the answer is "no" are reported as risky.
 *
 * Only executed when RiskAnalysis = 1 in the control settings.
 * The results are appended to the output file via OutputWriter::writeRiskAnalysis.
 *
 * @complexity O(R * V * E^2) where R = number of reviewers, V = vertices, E = edges.
 */
void CommandLineInterface::riskAnalysis() {
    if (!dataLoaded) {
        cout << "No data loaded. Use option 1 first.\n";
        return;
    }
    if (!assignmentRun) {
        cout << "Run the assignment algorithm first (option 3).\n";
        return;
    }
    if (control.riskAnalysis == 0) {
        cout << "Risk analysis is disabled in the loaded file (RiskAnalysis = 0).\n";
        return;
    }

    ReviewerAssignmentSolver riskSolver(submissions, reviewers, params, control);
    riskSolver.solve();
    lastRiskyReviewers = riskSolver.computeRiskyReviewers();
    riskAnalysisRun = true;

    if (lastRiskyReviewers.empty()) {
        cout << "No risky reviewers found. A full assignment remains possible even if any single reviewer is absent.\n";
    } else {
        cout << "Risky reviewers (their absence makes full assignment impossible):";
        for (int id : lastRiskyReviewers) cout << " " << id;
        cout << "\n";
    }

    try {
        OutputWriter::writeRiskAnalysis(control.outputFileName, control.riskAnalysis, lastRiskyReviewers);
        cout << "Risk analysis appended to " << control.outputFileName << "\n";
    } catch (const exception& e) {
        cerr << e.what() << "\n";
    }
}

/**
 * @brief Exports the latest assignment results to a file.
 *
 * The user chooses the output filename.
 */
void CommandLineInterface::exportOutputFile() {
    if (!dataLoaded) {
        cout << "No data loaded. Use option 1 first.\n";
        return;
    }

    if (!assignmentRun) {
        cout << "Run the assignment algorithm first.\n";
        return;
    }

    cout << "Enter output filename: ";
    string filename;
    getline(cin, filename);

    if (filename.empty()) {
        cerr << "Error: filename cannot be empty.\n";
        return;
    }

    try {
        OutputWriter::writeAssignments(filename, lastAssignments, lastMissingReviews);
        cout << "Output written to " << filename << "\n";
    } catch (const exception& e) {
        cerr << e.what() << "\n";
    }
}