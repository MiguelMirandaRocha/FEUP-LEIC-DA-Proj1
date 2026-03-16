#ifndef OUTPUT_WRITER_H
#define OUTPUT_WRITER_H

#include <string>
#include <vector>
#include "Types.h"

using namespace std;

/**
 * @defgroup Output Output
 * @brief CSV output formatting utilities.
 */

/**
 * @ingroup Output
 * @brief Static utility class for writing assignment and risk results to CSV files.
 *
 * Owns no state. Writes exactly the formats specified in the project spec (Figures 2, 3, 4).
 * All listing sections are sorted as required.
 */
class OutputWriter {
public:
    /**
     * @brief Writes reviewer assignment results to a CSV output file.
     *
     * Always writes:
     * - `#SubmissionId,ReviewerId,Match` — sorted by submissionId
     * - `#ReviewerId,SubmissionId,Match` — dual view, sorted by reviewerId
     * - `#Total: N` — count of successful assignment pairs
     *
     * If `missing` is non-empty (partial assignment), also appends:
     * - `#SubmissionId,Domain,MissingReviews` — sorted by submissionId
     *
     * Both sections coexist in the same file when the assignment is partial.
     *
     * @param filename     Path to the output file (created or overwritten).
     * @param assignments  Successful assignments, pre-sorted by submissionId.
     * @param missing      Submissions that fell short of minReviewsPerSubmission; empty on full success.
     * @throws std::runtime_error if the file cannot be opened for writing.
     */
    static void writeAssignments(const string& filename,
                                 const vector<Assignment>& assignments,
                                 const vector<MissingReview>& missing);

    /**
     * @brief Appends the risk analysis section to an existing output file.
     *
     * Opens in append mode so it can follow the assignment section written by writeAssignments().
     * The order of sections within the file is immaterial per spec.
     *
     * @param filename        Path to the file to append to (must already exist).
     * @param K               The RiskAnalysis parameter value (written as `#Risk Analysis: K`).
     * @param riskyReviewers  Sorted reviewer IDs whose individual absence breaks assignment.
     *                        Pass an empty vector when no reviewer is risky — a blank line is written.
     * @throws std::runtime_error if the file cannot be opened for appending.
     */
    static void writeRiskAnalysis(const string& filename,
                                  int K,
                                  const vector<int>& riskyReviewers);
};

#endif
