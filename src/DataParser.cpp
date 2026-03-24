#include "DataParser.h"

#include <sstream>
#include <unordered_set>

/**
 * @brief Parses the input file and fills all data structures.
 *
 * This function reads the input file line by line and separates
 * the content into different sections:
 * - Submissions
 * - Reviewers
 * - Parameters
 * - Control settings
 *
 * It also collects errors found during parsing.
 *
 * @param filename Input file path.
 * @param submissions Output vector of submissions.
 * @param reviewers Output vector of reviewers.
 * @param params Output parameters structure.
 * @param control Output control settings.
 * @param errors Vector where parsing errors are stored.
 *
 * @return true if parsing was successful, false otherwise.
 */
bool DataParser::parse(const string& filename,
                       vector<Submission>& submissions,
                       vector<Reviewer>& reviewers,
                       Parameters& params,
                       ControlSettings& control,
                       vector<string>& errors) {

    ifstream file(filename);
    if (!file.is_open()) {
        errors.push_back("Cannot open file: " + filename);
        return false;
    }

    // Default output filename
    control.outputFileName = "output.csv";

    /**
     * Keeps track of which section of the file we are reading
     */
    enum State { NONE, SUBMISSIONS, REVIEWERS, PARAMETERS, CONTROL };
    State state = NONE;

    unordered_set<int> seenSubs, seenRevs;
    bool ok = true;
    string line;

    while (getline(file, line)) {
        string trimmed = trim(line);
        if (trimmed.empty()) continue;

        // Change parsing state depending on section headers
        if (trimmed == "#Submissions"){ state = SUBMISSIONS; continue; }
        if (trimmed == "#Reviewers"){ state = REVIEWERS; continue; }
        if (trimmed == "#Parameters"){ state = PARAMETERS; continue; }
        if (trimmed == "#Control") { state = CONTROL; continue; }

        // Ignore comment lines
        if (trimmed[0] == '#') continue;

        switch (state) {
            case SUBMISSIONS:
                ok &= parseSubmissionLine(trimmed, submissions, seenSubs, errors);
                break;

            case REVIEWERS:
                ok &= parseReviewerLine(trimmed, reviewers, seenRevs, errors);
                break;

            case PARAMETERS:
                ok &= parseParameterLine(trimmed, params, errors);
                break;

            case CONTROL:
                ok &= parseControlLine(trimmed, control, errors);
                break;

            default:
                break;
        }
    }

    return ok;
}

/**
 * @brief Removes whitespace from both ends of a string.
 *
 * Used to clean lines before processing.
 *
 * @param s Input string.
 * @return Trimmed string.
 */
string DataParser::trim(const string& s) {
    const string ws = " \t\r\n";
    size_t start = s.find_first_not_of(ws);
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(ws);
    return s.substr(start, end - start + 1);
}

/**
 * @brief Splits a CSV line into tokens.
 *
 * - Removes comments (anything after '#')
 * - Splits by commas
 * - Removes surrounding quotes
 *
 * @param line Input line.
 * @return Vector of parsed tokens.
 */
vector<string> DataParser::splitCSV(const string& line) {
    string stripped = line;

    // Remove inline comments
    size_t comment = stripped.find('#');
    if (comment != string::npos)
        stripped = stripped.substr(0, comment);

    vector<string> tokens;
    stringstream ss(stripped);
    string token;

    while (getline(ss, token, ',')) {
        token = trim(token);

        // Remove quotes if present
        if (token.size() >= 2 && token.front() == '"' && token.back() == '"')
            token = token.substr(1, token.size() - 2);

        tokens.push_back(token);
    }

    return tokens;
}

/**
 * @brief Parses one submission line.
 *
 * Validates the format and stores the submission if valid.
 *
 * @return true if successful, false otherwise.
 */
bool DataParser::parseSubmissionLine(const string& line,
                                     vector<Submission>& out,
                                     unordered_set<int>& seen,
                                     vector<string>& errors) {

    auto tokens = splitCSV(line);

    if (tokens.size() < 5) {
        errors.push_back("Submission line has too few fields: " + line);
        return false;
    }

    Submission s;

    try {
        s.id = stoi(tokens[0]);
        s.title = tokens[1];
        s.authors = tokens[2];
        s.email = tokens[3];
        s.primaryTopic = stoi(tokens[4]);
        s.secondaryTopic = (tokens.size() >= 6 && !tokens[5].empty()) ? stoi(tokens[5]) : 0;
    } catch (...) {
        errors.push_back("Submission line has invalid values: " + line);
        return false;
    }

    // Check for duplicate IDs
    if (seen.count(s.id)) {
        errors.push_back("Duplicate submission id: " + to_string(s.id));
        return false;
    }

    seen.insert(s.id);
    out.push_back(s);
    return true;
}

/**
 * @brief Parses one reviewer line.
 *
 * Similar to submission parsing but for reviewers.
 *
 * @return true if successful, false otherwise.
 */
bool DataParser::parseReviewerLine(const string& line,
                                   vector<Reviewer>& out,
                                   unordered_set<int>& seen,
                                   vector<string>& errors) {

    auto tokens = splitCSV(line);

    if (tokens.size() < 4) {
        errors.push_back("Reviewer line has too few fields: " + line);
        return false;
    }

    Reviewer r;

    try {
        r.id = stoi(tokens[0]);
        r.name = tokens[1];
        r.email = tokens[2];
        r.primaryExpertise = stoi(tokens[3]);
        r.secondaryExpertise = (tokens.size() >= 5 && !tokens[4].empty()) ? stoi(tokens[4]) : 0;
    } catch (...) {
        errors.push_back("Reviewer line has invalid values: " + line);
        return false;
    }

    if (seen.count(r.id)) {
        errors.push_back("Duplicate reviewer id: " + to_string(r.id));
        return false;
    }

    seen.insert(r.id);
    out.push_back(r);
    return true;
}

/**
 * @brief Parses a parameter line.
 *
 * Matches keys like:
 * - MinReviewsPerSubmission
 * - MaxReviewsPerReviewer
 * etc.
 *
 * @return true if valid, false otherwise.
 */
bool DataParser::parseParameterLine(const string& line,
                                    Parameters& out,
                                    vector<string>& errors) {

    auto tokens = splitCSV(line);

    if (tokens.size() < 2) {
        errors.push_back("Malformed parameter line (missing value): " + line);
        return false;
    }

    const string& key = tokens[0];
    int value = 0;

    try { value = stoi(tokens[1]); }
    catch (...) {
        errors.push_back("Parameters: invalid value for key: " + key);
        return false;
    }

    if (key == "MinReviewsPerSubmission") out.minReviewsPerSubmission = value;
    else if (key == "MaxReviewsPerReviewer") out.maxReviewsPerReviewer = value;
    else if (key == "PrimaryReviewerExpertise") out.primaryReviewerExpertise = value;
    else if (key == "SecondaryReviewerExpertise") out.secondaryReviewerExpertise = value;
    else if (key == "PrimarySubmissionDomain") out.primarySubmissionDomain = value;
    else if (key == "SecondarySubmissionDomain") out.secondarySubmissionDomain = value;
    else {
        errors.push_back("Parameters: unknown key: " + key);
        return false;
    }

    return true;
}

/**
 * @brief Parses control settings from the input.
 *
 * Controls features like:
 * - whether to generate assignments
 * - whether to run risk analysis
 * - output file name
 *
 * @return true if valid, false otherwise.
 */
bool DataParser::parseControlLine(const string& line,
                                  ControlSettings& out,
                                  vector<string>& errors) {

    auto tokens = splitCSV(line);

    if (tokens.size() < 2) {
        errors.push_back("Malformed control line (missing value): " + line);
        return false;
    }

    const string& key = tokens[0];

    if (key == "GenerateAssignments") {
        try { out.generateAssignments = stoi(tokens[1]); }
        catch (...) {
            errors.push_back("Control: invalid value for GenerateAssignments");
            return false;
        }

    } else if (key == "RiskAnalysis") {
        try { out.riskAnalysis = stoi(tokens[1]); }
        catch (...) {
            errors.push_back("Control: invalid value for RiskAnalysis");
            return false;
        }

    } else if (key == "OutputFileName") {
        if (!tokens[1].empty())
            out.outputFileName = tokens[1];

    } else {
        errors.push_back("Control: unknown key: " + key);
        return false;
    }

    return true;
}