#include "OutputWriter.h"

#include <fstream>
#include <algorithm>
#include <stdexcept>
using namespace std;

/**
 * @brief Writes the assignment results to an output file.
 *
 * This function outputs:
 * - assignments sorted by submission
 * - assignments sorted by reviewer
 * - total number of assignments
 * - missing reviews (if any)
 *
 * The format follows the one specified in the project statement.
 *
 * @param filename Output file path.
 * @param assignments List of computed assignments.
 * @param missing List of missing reviews (if solution is incomplete).
 */
void OutputWriter::writeAssignments(const string& filename,
                                    const vector<Assignment>& assignments,
                                    const vector<MissingReview>& missing) {
    ofstream file(filename);

    if (!file.is_open())
        throw runtime_error("Cannot open output file: " + filename);

    /**
     * Sort assignments by submission (SubmissionId, ReviewerId)
     */
    vector<Assignment> bySubmission = assignments;
    sort(bySubmission.begin(), bySubmission.end(),
              [](const Assignment& a, const Assignment& b) {
                  if (a.submissionId != b.submissionId)
                      return a.submissionId < b.submissionId;
                  return a.reviewerId < b.reviewerId;
              });

    file << "#SubmissionId,ReviewerId,Match\n";
    for (const Assignment& a : bySubmission) {
        file << a.submissionId << ", "
             << a.reviewerId << ", "
             << a.matchedDomain << "\n";
    }

    /**
     * Sort assignments by reviewer (ReviewerId, SubmissionId)
     */
    vector<Assignment> byReviewer = assignments;
    sort(byReviewer.begin(), byReviewer.end(),
              [](const Assignment& a, const Assignment& b) {
                  if (a.reviewerId != b.reviewerId)
                      return a.reviewerId < b.reviewerId;
                  return a.submissionId < b.submissionId;
              });

    file << "#ReviewerId,SubmissionId,Match\n";
    for (const Assignment& a : byReviewer) {
        file << a.reviewerId << ", "
             << a.submissionId << ", "
             << a.matchedDomain << "\n";
    }

    /**
     * Write total number of assignments
     */
    file << "#Total: " << assignments.size() << "\n";

    /**
     * If there are missing reviews, output them
     */
    if (!missing.empty()) {
        vector<MissingReview> sortedMissing = missing;

        sort(sortedMissing.begin(), sortedMissing.end(),
                  [](const MissingReview& a, const MissingReview& b) {
                      if (a.submissionId != b.submissionId)
                          return a.submissionId < b.submissionId;
                      return a.domain < b.domain;
                  });

        file << "#SubmissionId,Domain,MissingReviews\n";
        for (const MissingReview& m : sortedMissing) {
            file << m.submissionId << ", "
                 << m.domain << ", "
                 << m.missingCount << "\n";
        }
    }
}

/**
 * @brief Appends risk analysis results to the output file.
 *
 * This is used in Task 2.3.
 * It writes the list of reviewers that, if removed,
 * would affect the assignment.
 *
 * @param filename Output file path.
 * @param K Number of risky reviewers to report.
 * @param riskyReviewers List of reviewer IDs considered risky.
 */
void OutputWriter::writeRiskAnalysis(const string& filename,
                                     int K,
                                     const vector<int>& riskyReviewers) {
    ofstream file(filename, ios::app);

    if (!file.is_open())
        throw runtime_error("Cannot open output file for risk analysis: " + filename);

    file << "#Risk Analysis: " << K << "\n";

    for (int i = 0; i < (int)riskyReviewers.size(); i++) {
        if (i > 0) file << ", ";
        file << riskyReviewers[i];
    }

    file << "\n";
}