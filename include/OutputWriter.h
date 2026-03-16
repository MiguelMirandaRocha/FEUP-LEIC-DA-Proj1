#ifndef OUTPUT_WRITER_H
#define OUTPUT_WRITER_H

#include <string>
#include <vector>
#include "Types.h"

using namespace std;

class OutputWriter {
public:
    // Successful assignment (assignments non-empty):
    //   writes #SubmissionId,ReviewerId,Match  sorted by submissionId
    //   writes #ReviewerId,SubmissionId,Match  sorted by reviewerId  (dual view, re-sorted)
    //   writes #Total: N
    // Unsuccessful (missing non-empty):
    //   writes #SubmissionId,Domain,MissingReviews  sorted by submissionId
    static void writeAssignments(const string& filename,
                                 const vector<Assignment>& assignments,
                                 const vector<MissingReview>& missing);

    // Writes #Risk Analysis: K  then sorted list of risky reviewer IDs.
    static void writeRiskAnalysis(const string& filename,
                                  int K,
                                  const vector<int>& riskyReviewers);
};

#endif