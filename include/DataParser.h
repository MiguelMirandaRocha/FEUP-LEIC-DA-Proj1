#ifndef DATA_PARSER_H
#define DATA_PARSER_H

#include <string>
#include <vector>
#include <fstream>
#include <unordered_set>
#include "Types.h"

using namespace std;

/**
 * @defgroup Parsing Parsing
 * @brief Handles reading and parsing the input CSV file.
 */

/**
 * @ingroup Parsing
 * @brief Utility class used to parse the input file.
 *
 * This class does not store any data.
 * All functions are static and are only used to read the file
 * and convert it into program structures.
 */
class DataParser {
public:
    /**
     * @brief Parses the entire input file.
     *
     * The file is divided into sections:
     * - Submissions
     * - Reviewers
     * - Parameters
     * - Control
     *
     * Each section is processed line by line.
     * Errors are collected but parsing continues.
     *
     * @param filename Path to the input file.
     * @param submissions Vector where parsed submissions are stored.
     * @param reviewers Vector where parsed reviewers are stored.
     * @param params Structure with algorithm parameters.
     * @param control Structure with control settings.
     * @param errors Vector where errors are stored.
     *
     * @return true if parsing finished without errors, false otherwise.
     */
    static bool parse(const string& filename,
                      vector<Submission>& submissions,
                      vector<Reviewer>& reviewers,
                      Parameters& params,
                      ControlSettings& control,
                      vector<string>& errors);

private:
    /**
     * @brief Removes whitespace from the beginning and end of a string.
     *
     * @param s Input string.
     * @return Trimmed string.
     */
    static string trim(const string& s);

    /**
     * @brief Splits a CSV line into tokens.
     *
     * - Removes inline comments (# ...)
     * - Splits by commas
     * - Trims each field
     * - Removes quotes if present
     *
     * @param line Input line.
     * @return Vector of parsed tokens.
     */
    static vector<string> splitCSV(const string& line);

    /**
     * @brief Parses one submission line.
     *
     * Checks for format errors and duplicate IDs.
     *
     * @param line Input line.
     * @param out Vector where the submission is stored.
     * @param seen Set of already seen IDs.
     * @param errors Vector where errors are stored.
     *
     * @return true if valid, false otherwise.
     */
    static bool parseSubmissionLine(const string& line,
                                    vector<Submission>& out,
                                    unordered_set<int>& seen,
                                    vector<string>& errors);

    /**
     * @brief Parses one reviewer line.
     *
     * Similar to submission parsing but for reviewers.
     *
     * @return true if valid, false otherwise.
     */
    static bool parseReviewerLine(const string& line,
                                  vector<Reviewer>& out,
                                  unordered_set<int>& seen,
                                  vector<string>& errors);

    /**
     * @brief Parses one parameter line.
     *
     * Example:
     * MinReviewsPerSubmission, 3
     *
     * @return true if valid, false otherwise.
     */
    static bool parseParameterLine(const string& line,
                                   Parameters& out,
                                   vector<string>& errors);

    /**
     * @brief Parses one control line.
     *
     * Example:
     * GenerateAssignments, 1
     *
     * @return true if valid, false otherwise.
     */
    static bool parseControlLine(const string& line,
                                 ControlSettings& out,
                                 vector<string>& errors);
};

#endif