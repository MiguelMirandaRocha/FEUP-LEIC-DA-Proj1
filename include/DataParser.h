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
 * @brief CSV input parsing utilities.
 */

/**
 * @ingroup Parsing
 * @brief Static utility class for parsing the conference CSV input format.
 *
 * Owns no state. All methods are static and stateless.
 * Called once per run by CommandLineInterface::loadInputFile().
 */
class DataParser {
public:
    /**
     * @brief Parses all four sections of a conference CSV file into domain objects.
     *
     * Sections must appear in order: Submissions, Reviewers, Parameters, Control.
     * Lines beginning with '#' are section headers or comments and are skipped.
     * Inline '#' comments are stripped from data rows before field splitting.
     *
     * @param filename     Path to the input CSV file.
     * @param submissions  Populated with parsed Submission objects (appended in order).
     * @param reviewers    Populated with parsed Reviewer objects (appended in order).
     * @param params       Populated with algorithm capacity parameters.
     * @param control      Populated with execution control settings.
     * @param errors       One entry appended per error found; parsing continues to collect all.
     * @return true if no errors were encountered; false if errors is non-empty.
     * @note Duplicate IDs within a section are treated as errors but do not stop parsing.
     * @complexity O(N + M) where N = number of submissions, M = number of reviewers.
     */
    static bool parse(const string& filename,
                      vector<Submission>& submissions,
                      vector<Reviewer>& reviewers,
                      Parameters& params,
                      ControlSettings& control,
                      vector<string>& errors);

private:
    /// @brief Strips leading and trailing whitespace from s.
    static string trim(const string& s);

    /**
     * @brief Strips any inline '#...' comment, then splits on commas and trims each token.
     * @return Vector of trimmed, unquoted field strings.
     */
    static vector<string> splitCSV(const string& line);

    /**
     * @brief Parses one submission data line and appends the result to out.
     * @param seen    Set of IDs already parsed in this section; used to detect duplicates.
     * @return false if the line produced an error.
     */
    static bool parseSubmissionLine(const string& line, vector<Submission>& out,
                                    unordered_set<int>& seen, vector<string>& errors);

    /**
     * @brief Parses one reviewer data line and appends the result to out.
     * @param seen    Set of IDs already parsed in this section; used to detect duplicates.
     * @return false if the line produced an error.
     */
    static bool parseReviewerLine(const string& line, vector<Reviewer>& out,
                                  unordered_set<int>& seen, vector<string>& errors);

    /**
     * @brief Parses one "Key, Value" parameter line and stores it in out.
     * @return false if the key is unrecognised or the value is malformed.
     */
    static bool parseParameterLine(const string& line, Parameters& out,
                                   vector<string>& errors);

    /**
     * @brief Parses one "Key, Value" control line and stores it in out.
     * @return false if the key is unrecognised or the value is malformed.
     */
    static bool parseControlLine(const string& line, ControlSettings& out,
                                 vector<string>& errors);
};

#endif