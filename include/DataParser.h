#ifndef DATA_PARSER_H
#define DATA_PARSER_H

#include <string>
#include <vector>
#include <fstream>
#include <unordered_set>
#include "Types.h"

using namespace std;

class DataParser {
public:
    // Parses all four sections of a .csv file into the structures.
    // Returns true only if parsing completed without errors.
    // @complexity O(N+M) where N=submissions, M=reviewers
    static bool parse(const string& filename,
                      vector<Submission>& submissions,
                      vector<Reviewer>& reviewers,
                      Parameters& params,
                      ControlSettings& control,
                      vector<string>& errors);

private:
    static string trim(const string& s);

    // Strips inline # comments, then splits on commas and trims each token.
    static vector<string> splitCSV(const string& line);

    // Each function parses one data line and appends to the output.
    static bool parseSubmissionLine(const string& line, vector<Submission>& out,
                                    unordered_set<int>& seen, vector<string>& errors);
    static bool parseReviewerLine(const string& line, vector<Reviewer>& out,
                                  unordered_set<int>& seen, vector<string>& errors);
    static bool parseParameterLine(const string& line, Parameters& out,
                                   vector<string>& errors);
    static bool parseControlLine(const string& line, ControlSettings& out,
                                 vector<string>& errors);
};

#endif