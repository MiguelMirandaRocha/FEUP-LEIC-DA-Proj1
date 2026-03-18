#include "OutputWriter.h"

#include <fstream>
#include <algorithm>
#include <stdexcept>

using namespace std;

void OutputWriter::writeAssignments(const string& filename, const vector<Assignment>& assignments, const vector<MissingReview>& missing) {
    ofstream file(filename);
    if (!file.is_open())
        throw runtime_error("Cannot open output file: " + filename);

    file << "#SubmissionId,ReviewerId,Match\n";
    for (const Assignment& a : assignments)
        file << a.submissionId << ", " << a.reviewerId << ", " << a.matchedDomain << "\n";

    vector<Assignment> byReviewer = assignments;
    sort(byReviewer.begin(), byReviewer.end(), [](const Assignment& a, const Assignment& b) {
        return a.reviewerId < b.reviewerId;
    });

    file << "#ReviewerId,SubmissionId,Match\n";
    for (const Assignment& a : byReviewer)
        file << a.reviewerId << ", " << a.submissionId << ", " << a.matchedDomain << "\n";

    file << "#Total: " << assignments.size() << "\n";

    if (!missing.empty()) {
        file << "#SubmissionId,Domain,MissingReviews\n";
        for (const MissingReview& m : missing)
            file << m.submissionId << ", " << m.domain << ", " << m.missingCount << "\n";
    }
}

void OutputWriter::writeRiskAnalysis(const string& filename, int K, const vector<int>& riskyReviewers) {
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