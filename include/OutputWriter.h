#ifndef OUTPUT_WRITER_H
#define OUTPUT_WRITER_H

#include <string>
#include <vector>
#include "Types.h"

using namespace std;

/**
 * @brief Utility class responsible for writing results to CSV files.
 *
 * This class does not store any data. It only formats and writes:
 * - assignment results
 * - risk analysis results
 *
 * All methods are static and follow the format required in the project.
 */
class OutputWriter {
public:
    /**
     * @brief Writes assignment results to a CSV file.
     *
     * The file will contain:
     * - assignments sorted by submission
     * - assignments sorted by reviewer
     * - total number of assignments
     *
     * If the assignment is not complete, it also writes
     * which submissions are missing reviews.
     *
     * @param filename Path to the output file.
     * @param assignments List of successful assignments.
     * @param missing List of missing review entries (empty if full assignment).
     *
     * @throws std::runtime_error if the file cannot be opened.
     */
    static void writeAssignments(const string& filename,
                                const vector<Assignment>& assignments,
                                const vector<MissingReview>& missing);

    /**
     * @brief Appends risk analysis results to a CSV file.
     *
     * This is added after the assignment section.
     * It lists reviewers whose removal would break the assignment.
     *
     * @param filename Path to the output file.
     * @param K Risk analysis parameter.
     * @param riskyReviewers List of risky reviewer IDs.
     *
     * @throws std::runtime_error if the file cannot be opened.
     */
    static void writeRiskAnalysis(const string& filename,
                                 int K,
                                 const vector<int>& riskyReviewers);
};

#endif