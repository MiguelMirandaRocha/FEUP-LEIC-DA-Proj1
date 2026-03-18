#ifndef TYPES_H
#define TYPES_H

#include <string>

/**
 * @defgroup DataModel Data Model
 * @brief Shared structs used across DataParser, FlowSolReviewerAssignmentSolverver, and OutputWriter.
 */

/** @ingroup DataModel
 * @brief A paper submission to be reviewed.
 */
struct Submission {
    int id;             ///< Unique submission identifier (1-based, from the CSV).
    std::string title;
    std::string authors;
    std::string email;
    int primaryTopic;   ///< Primary domain (1..K). Mandatory.
    int secondaryTopic; ///< Secondary domain (1..K), or 0 if absent.
};

/** @ingroup DataModel
 * @brief A reviewer who can be assigned submissions.
 */
struct Reviewer {
    int id;             ///< Unique reviewer identifier (1-based, from the CSV).
    std::string name;
    std::string email;
    int primaryExpertise;   ///< Primary expertise domain (1..K). Mandatory.
    int secondaryExpertise; ///< Secondary expertise domain (1..K), or 0 if absent.
};

/** @ingroup DataModel
 * @brief Algorithm capacity parameters read from the #Parameters CSV section.
 */
struct Parameters {
    int minReviewsPerSubmission; ///< Minimum reviewers required per paper (source→submission capacity).
    int maxReviewsPerReviewer;   ///< Maximum papers a reviewer can be assigned (reviewer→sink capacity).

    /// Parsed from CSV but do not directly drive algorithm behaviour.
    /// GenerateAssignments in ControlSettings controls which combination is used.
    int primaryReviewerExpertise;
    int secondaryReviewerExpertise;
    int primarySubmissionDomain;
    int secondarySubmissionDomain;
};

/** @ingroup DataModel
 * @brief Output and execution control settings read from the #Control CSV section.
 */
struct ControlSettings {
    int generateAssignments; ///< 0 = run but no output; 1 = primary domains; 2 = primary+secondary submission domains.
    int riskAnalysis;        ///< 0 = none; 1 = identify reviewers whose absence breaks assignment (K=1).
    std::string outputFileName; ///< Output file path; overridden by the CLI argument in batch mode.
};

/** @ingroup DataModel
 * @brief A single successful reviewer-submission assignment produced by ReviewerAssignmentSolver.
 */
struct Assignment {
    int submissionId;  /// ID of the @ref Submission
    int reviewerId;    /// ID of the @ref Reviewer
    int matchedDomain; ///< The submission domain used for the match (primaryTopic or secondaryTopic).
};

/** @ingroup DataModel
 * @brief Per-submission shortfall when full assignment is not achievable.
 *
 * @note Reporting a MissingReview is optional per spec — a plain warning message is the
 *       minimum requirement. This struct enables the more specific per-submission breakdown.
 */
struct MissingReview {
    int submissionId;
    int domain;       ///< The submission domain for which reviewers are missing.
    int missingCount; ///< Number of additional reviewers still needed.
};

#endif