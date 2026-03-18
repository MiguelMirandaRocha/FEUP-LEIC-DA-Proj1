#include "CommandLineInterface.h"
#include "DataParser.h"
#include "ReviewerAssignmentSolver.h"
#include "OutputWriter.h"

#include <iostream>
#include <limits>

using namespace std;
// entry point of the interface
// -> if there are no arguments, start interactive mode
// -> if arguments match -b input.csv [risk.csv], start batch mode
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

void CommandLineInterface::runBatchMode(const string& inputFile, const string& outputFile) {
    submissions.clear();
    reviewers.clear();
    lastAssignments.clear();
    lastMissingReviews.clear();
    assignmentRun = false;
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

    if (control.generateAssignments != 0 && control.generateAssignments != 1) {
        cerr << "Task 2.1 currently supports only GenerateAssignments = 0 or 1.\n";
        return;
    }

    ReviewerAssignmentSolver solver(submissions, reviewers, params);
    solver.solve();

    lastAssignments = solver.getAssignments();
    lastMissingReviews = solver.getMissingReviews();
    assignmentRun = true;

    try {
        OutputWriter::writeAssignments(outputFile, lastAssignments, lastMissingReviews);
        cout << "Batch mode completed. Output written to " << outputFile << "\n";
    } catch (const exception& e) {
        cerr << e.what() << "\n";
    }
}

void CommandLineInterface::printUsage() const {
    cerr << "Invalid arguments.\n";
    cerr << "Usage:\n";
    cerr << "  Interactive: ./myProg\n";
    cerr << "  Batch:       ./myProg -b input.csv output.csv\n";
}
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

void CommandLineInterface::waitForEnter() const {
    cout << "\nPress ENTER to continue...";
    cin.get();
}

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


void CommandLineInterface::loadInputFile() {
    cout << "Enter input CSV file: ";
    string filename;
    getline(cin, filename);

    if (filename.empty()) {
        cerr << "Error: filename cannot be empty.\n";
        return;
    }

    // reset any previously loaded data before attempting a new load
    submissions.clear();
    reviewers.clear();
    lastAssignments.clear();
    lastMissingReviews.clear();
    assignmentRun = false;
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

void CommandLineInterface::showExploreMenu() const {
    cout << "--- Explore Data ---\n";
    cout << "1. View Submissions\n";
    cout << "2. View Reviewers\n";
    cout << "3. View Parameters & Control Settings\n";
    cout << "4. Print all data\n";
    cout << "0. Back\n";
    cout << "Option: ";
}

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

void CommandLineInterface::handleShowAllData() const {
    handleShowSubmissions();
    handleShowReviewers();
    handleShowParameters();
}

void CommandLineInterface::runAssignmentAlgorithm() {
    if (!dataLoaded) {
        cout << "No data loaded. Use option 1 first.\n";
        return;
    }

    if (control.generateAssignments != 0 && control.generateAssignments != 1) {
        cout << "Task 2.1 currently supports only GenerateAssignments = 0 or 1.\n";
        return;
    }

    ReviewerAssignmentSolver solver(submissions, reviewers, params);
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

void CommandLineInterface::riskAnalysis() {
    if (!dataLoaded) {
        cout << "No data loaded. Use option 1 first.\n";
        return;
    }
    cout << "Not yet implemented.\n";
}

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