#ifndef TYPES_H
#define TYPES_H
using namespace std;
#include <string>

/**
 * @brief Represents a paper submission.
 */
struct Submission {
    int id;             ///< Unique submission ID
    string title;
    string authors;
    string email;
    int primaryTopic;   ///< Main topic of the submission
    int secondaryTopic; ///< Secondary topic (0 if none)
};

/**
 * @brief Represents a reviewer.
 */
struct Reviewer {
    int id;                 ///< Unique reviewer ID
    string name;
    string email;
    int primaryExpertise;   ///< Main expertise area
    int secondaryExpertise; ///< Secondary expertise (0 if none)
};

/**
 * @brief Parameters used by the assignment algorithm.
 */
struct Parameters {
    int minReviewsPerSubmission; ///< Minimum number of reviews per submission
    int maxReviewsPerReviewer;   ///< Maximum number of reviews per reviewer

    // Extra values read from the input file
    int primaryReviewerExpertise;
    int secondaryReviewerExpertise;
    int primarySubmissionDomain;
    int secondarySubmissionDomain;
};

/**
 * @brief Settings that control how the program runs.
 */
struct ControlSettings {
    int generateAssignments;   ///< Controls assignment generation mode
    int riskAnalysis;          ///< Controls risk analysis mode
    string outputFileName; ///< Name of the output file
};

/**
 * @brief Represents one successful assignment.
 *
 * Each object links one submission to one reviewer.
 */
struct Assignment {
    int submissionId;  ///< ID of the submission
    int reviewerId;    ///< ID of the reviewer
    int matchedDomain; ///< Domain used for the match
};

/**
 * @brief Represents missing reviews for a submission.
 */
struct MissingReview {
    int submissionId;  ///< Submission with missing reviews
    int domain;        ///< Domain where reviews are missing
    int missingCount;  ///< Number of missing reviews
};

#endif