#include "OutputWriter.h"

#include <fstream>
#include <algorithm>
#include <stdexcept>

using namespace std;

void OutputWriter::writeAssignments(const string& filename,
                                    const vector<Assignment>& assignments,
                                    const vector<MissingReview>& missing) {
    ofstream file(filename);
    if (!file.is_open())
        throw runtime_error("Cannot open output file: " + filename);

    if (missing.empty()) {
        // Primary view: sorted by submissionId (already sorted by FlowSolver)
        file << "#SubmissionId,ReviewerId,Match\n";
        for (const Assignment& a : assignments)
            file << a.submissionId << "," << a.reviewerId << "," << a.matchedDomain << "\n";

        // Dual view: re-sorted by reviewerId
        vector<Assignment> byReviewer = assignments;
        sort(byReviewer.begin(), byReviewer.end(), [](const Assignment& a, const Assignment& b) {
            return a.reviewerId < b.reviewerId;
        });

        file << "#ReviewerId,SubmissionId,Match\n";
        for (const Assignment& a : byReviewer)
            file << a.reviewerId << "," << a.submissionId << "," << a.matchedDomain << "\n";

        file << "#Total: " << assignments.size() << "\n";
    } else {
        // Incomplete assignment — report missing reviews
        file << "#SubmissionId,Domain,MissingReviews\n";
        for (const MissingReview& m : missing)
            file << m.submissionId << "," << m.domain << "," << m.missingCount << "\n";
    }
}

void OutputWriter::writeRiskAnalysis(const string& filename,
                                     int K,
                                     const vector<int>& riskyReviewers) {
    ofstream file(filename);
    if (!file.is_open())
        throw runtime_error("Cannot open risk output file: " + filename);

    file << "#Risk Analysis: " << K << "\n";
    for (int id : riskyReviewers)
        file << id << "\n";
}