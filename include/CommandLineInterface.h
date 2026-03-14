#ifndef COMMAND_LINE_INTERFACE_H
#define COMMAND_LINE_INTERFACE_H

#include <string>

class CommandLineInterface {
public:
    void start(int argc, char* argv[]);
    void run();

private:
    void runBatchMode(const std::string& inputFile, const std::string& riskFile);
    void printUsage() const;

    void showMenu() const;
    int getOption() const;
    void waitForEnter() const;
    
    void loadInputFile();
    void dataValidator();
    void runAssignmentAlgorithm();
    void riskAnalysis();
    void exportOutputFile();
};

#endif