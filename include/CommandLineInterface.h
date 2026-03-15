#ifndef COMMAND_LINE_INTERFACE_H
#define COMMAND_LINE_INTERFACE_H

#include <string>
#include <vector>
#include "Types.h"

using namespace std;

class CommandLineInterface {
public:
    void start(int argc, char* argv[]);
    void run();

private:
    // --- Data ---
    vector<Submission> submissions;
    vector<Reviewer>   reviewers;
    Parameters         params;
    ControlSettings    control;
    bool               dataLoaded = false;

    // --- Batch / startup ---
    void runBatchMode(const string& inputFile, const string& riskFile);
    void printUsage() const;

    // --- Menu helpers ---
    void showMenu() const;
    int  getOption() const;
    void waitForEnter() const;

    // --- Menu actions ---
    void loadInputFile();
    void dataValidator() const;
    void runAssignmentAlgorithm();
    void riskAnalysis();
    void exportOutputFile();
};

#endif