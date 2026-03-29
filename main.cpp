#include "CommandLineInterface.h"

/**
 * @brief Program entry point.
 *
 * Instantiates CommandLineInterface and delegates all argument handling
 * and execution (interactive or batch mode) to it.
 *
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line argument strings.
 * @return 0 on normal exit.
 */
int main(int argc, char* argv[]) {
    CommandLineInterface cli;
    cli.start(argc, argv);
    return 0;
}