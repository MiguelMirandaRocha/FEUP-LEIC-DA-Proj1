#include "CommandLineInterface.h"

#include <iostream>
#include <limits>

//entry point of the interface
//-> if there are no arguments, start interactive mode
//-> if arguments match -b input.csv [risk.csv], start batch mode
void CommandLineInterface::start(int argc, char* argv[]) {

    // command line interface
    if (argc == 1) {
        run();
        return;
    }

    // batch mode: risk output file is optional
    if (argc >= 3 && argc <= 4 && std::string(argv[1]) == "-b") {
        std::string riskFile = (argc == 4) ? argv[3] : "";
        runBatchMode(argv[2], riskFile);
        return;
    }

    // invalid args
    printUsage();
}

void CommandLineInterface::runBatchMode(const std::string& inputFile, const std::string& riskFile) {

    std::cout << "Running in batch mode\n";
    std::cout << "Input file: " << inputFile << std::endl;

    if (!riskFile.empty())
        std::cout << "Risk output: " << riskFile << std::endl;

    std::cout << "Processing assignment tool...\n";
}

void CommandLineInterface::printUsage() const {
    std::cerr << "Invalid arguments.\n";
    std::cerr << "Usage:\n";
    std::cerr << "  Interactive: ./myProg\n";
    std::cerr << "  Batch:       ./myProg -b input.csv [risk_output.csv]\n";
}

void CommandLineInterface::run() {
    int option = -1;

    do {
        showMenu();
        option = getOption();

        switch (option) {
            case 1:
                loadInputFile();
                break;

            case 2:
                dataValidator();
                break;

            case 3:
                runAssignmentAlgorithm();
                break;

            case 4:
                riskAnalysis();
                break;

            case 5:
                exportOutputFile();
                break;

            case 0:
                std::cout << "Exiting program\n";
                break;

            default:
                std::cout << "Invalid option.\n";
        }

        std::cout << std::endl;

    } while (option != 0);
}

void CommandLineInterface::showMenu() const {
    std::cout << "========================================\n";
    std::cout << "   Scientific Conference Assignment Tool\n";
    std::cout << "========================================\n";
    std::cout << "1. Load input CSV file\n";
    std::cout << "2. Validate data\n";
    std::cout << "3. Generate assignments\n";
    std::cout << "4. Run risk analysis\n";
    std::cout << "5. Export output\n";
    std::cout << "0. Exit\n";
    std::cout << "Option: ";
}

void CommandLineInterface::waitForEnter() const {
    std::cout << "\nPress ENTER to continue...";
    std::cin.get();
}

int CommandLineInterface::getOption() const {
    int option;

    if (!(std::cin >> option)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return option;
}

//not implemented
void CommandLineInterface::loadInputFile() {
    /*
        this function should:
            ask for file path
            check if it is empty
            check if it ends in .csv
            call parser
            store the loaded data somewhere
            report success or errors 
    */
    std::string file;

    std::cout << "Enter input CSV file: ";
    std::getline(std::cin, file);

    if (file.empty()) {
        std::cerr << "Error: file name cannot be empty.\n";
        return;
    }

    std::cout << "Loading file: " << file << std::endl;
}


//not implemented
void CommandLineInterface::dataValidator() {
    //this function should: validate the currently dataset & say if data was loaded or not
    std::cout << "Validating data...\n";
}

//not implemented
void CommandLineInterface::runAssignmentAlgorithm() {
    /*
        this function should:
            build the flow network
            compute one feasible assignment
            store the result
            display a success/failure summary
    */
    
    std::cout << "Generating assignments\n";
}

//not implemented
void CommandLineInterface::riskAnalysis() {
    std::string riskFile;

    std::cout << "Enter risk analysis output file: ";
    std::getline(std::cin, riskFile);

    if (riskFile.empty()) {
        std::cerr << "Error: risk output file cannot be empty.\n";
        return;
    }

    std::cout << "Running risk analysis -> " << riskFile << std::endl;
}

//not implemented
void CommandLineInterface::exportOutputFile() {
    /*
        this function should:
            ask for an output filename
            write the assignment results in the required format
    */
    
    std::string outputFile;

    std::cout << "Enter output file: ";
    std::getline(std::cin, outputFile);

    if (outputFile.empty()) {
        std::cerr << "Error: output file cannot be empty.\n";
        return;
    }

    std::cout << "Exporting output to: " << outputFile << std::endl;
}