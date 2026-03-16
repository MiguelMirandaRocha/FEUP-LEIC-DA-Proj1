#ifndef OUTPUT_WRITER_H
#define OUTPUT_WRITER_H

#include <string>
#include <vector>
#include "Types.h"

using namespace std;

class OutputWriter {
public:
    // Writes #SubmissionId,ReviewerId,Match sorted by submissionId,
    // then #ReviewerId,SubmissionId,Match sorted by reviewerId, then #Total: N.
    // If missing is non-empty, also appends #SubmissionId,Domain,MissingReviews.
    // Both sections appear in the same file for partial assignments.
    static void writeAssignments(const string& filename, const vector<Assignment>& assignments, const vector<MissingReview>& missing);

    // Appends #Risk Analysis: K then risky reviewer IDs as a single comma-separated line
    // (or a blank line if none are risky) to the same filename as writeAssignments.
    static void writeRiskAnalysis(const string& filename, int K, const vector<int>& riskyReviewers);
};

#endif